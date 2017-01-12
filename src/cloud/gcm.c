/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "src/cloud/gcm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "iota/cloud/weave.h"
#include "iota/const_buffer.h"
#include "iota/http_util.h"
#include "iota/json_parser.h"
#include "iota/provider/httpc.h"
#include "iota/settings.h"
#include "src/cloud/gcm_ack_queue.h"
#include "src/cloud/gcm_state_machine.h"
#include "src/cloud/weave.h"
#include "src/cloud/weave_command.h"
#include "src/cloud/weave_http.h"
#include "src/cloud/weave_state_machine.h"
#include "src/schema/command_context.h"
#include "src/log.h"

#define IOTA_GCM_URL_BUFFER_LEN 512

static const unsigned kGcmConnectInactivityTimeout = 62000;

static const char kGcmRegisterPath[] = "subscribe";
static const char kGcmConnectPath[] = "bind";

// The GCM field key for authorized entities in the register request.
static const char kGcmAuthorizedEntityName[] = "authorizedEntity";

// The GCM field key for the data array with the Weave notification.
static const char kGcmDataName[] = "data";

// The GCM literal "key" in the data key/value pair.
static const char kGcmKeyName[] = "key";

// The GCM field key for the value in the data key/value pair.
static const char kGcmValueName[] = "value";

// The GCM text value that denotes a notification in the data key/value pair,
// i.e., {"key":"notification","value":"..."}
static const char kGcmNotification[] = "notification";

// The GCM field key that the Weave server uses to specify the object kind.
static const char kGcmKindName[] = "kind";

// The GCM value that specifies this kind of object is a Weave notification.
static const char kGcmWeaveNotification[] = "weave#notification";

// The GCM field key for the notification type.
static const char kGcmTypeName[] = "type";

// The GCM value that specifies this is a notification for a command created.
static const char kGcmCommandCreated[] = "COMMAND_CREATED";

// The GCM value that specifies this is a notification for a command cancelled.
static const char kGcmCommandCancelled[] = "COMMAND_CANCELLED";

// The GCM value that specifies this is a notification for a command expired.
static const char kGcmCommandExpired[] = "COMMAND_EXPIRED";

// The GCM field key for the command.
static const char kGcmCommandName[] = "command";

// The GCM value that specifies this is a notification for deleting a device.
static const char kGcmDeviceDeleted[] = "DEVICE_DELETED";

// The GCM value that specifies this is a notification that the device ACL was
// updated.
static const char kGcmDeviceAclUpdated[] = "DEVICE_ACL_UPDATED";

// The GCM field key for the device's ID.
static const char kGcmDeviceId[] = "deviceId";

typedef enum {
  kIotaGcmPayloadTypeUnknown = 0,
  // GCM periodically sends empty payloads to keep the connection alive.
  kIotaGcmPayloadTypeEmpty = 1,
  // Before GCM stops sending messages, it sends one with a CONNECTION_DRAINING
  // payload that signifies that the device should reconnect.
  kIotaGcmPayloadTypeConnectionDraining = 2,
  // This is a message from the Weave server, e.g., a COMMAND_CREATED message.
  // The GCM payload has "key":"notification" in the "data" section, and the
  // corresponding value is the actual notification. The actual notification
  // type is specified by the IotaGcmNotificationType enum below.
  kIotaGcmPayloadTypeWeaveNotification = 3,
} IotaGcmPayloadType;

// If the payload is a notification (kIotaGcmPayloadTypeWeaveNotification
// above), this enum specifies what type of notification it is.
typedef enum {
  kIotaGcmNotificationTypeUnknown = 0,
  // "type": "COMMAND_CREATED"
  kIotaGcmNotificationTypeCommandCreated = 1,
  // "type": "COMMAND_CANCELLED"
  kIotaGcmNotificationTypeCommandCancelled = 2,
  // "type": "COMMAND_EXPIRED"
  kIotaGcmNotificationTypeCommandExpired = 3,
  // "type": "DEVICE_DELETED"
  kIotaGcmNotificationTypeDeviceDeleted = 4,
  // "type": "DEVICE_ACL_UPDATED"
  kIotaGcmNotificationTypeDeviceAclUpdated = 5,
} IotaGcmNotificationType;

static bool iota_gcm_get_gcm_registration_id_(
    const IotaConstBuffer* result_json,
    IotaConstBuffer* gcm_registration_id) {
  if (result_json == NULL || gcm_registration_id == NULL) {
    return false;
  }

  *gcm_registration_id = iota_const_buffer(NULL, 0);

  IotaJsonContext json_context;
  IotaStatus tokenize_status = iota_tokenize_json(&json_context, result_json);
  if (!is_iota_status_success(tokenize_status)) {
    return false;
  }

  IotaField fields[] = {
      iota_field_byte_array(kGcmTokenName, gcm_registration_id,
                            kIotaFieldRequired),
  };

  IotaStatus scan_status = iota_scan_json(&json_context, fields,
                                          iota_field_count(sizeof(fields)), 0);

  return is_iota_status_success(scan_status);
}

static ssize_t iota_gcm_handle_register_(IotaStatus request_status,
                                         IotaHttpClientResponse* response,
                                         void* user_data) {
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;

  if (!is_iota_status_success(request_status)) {
    IOTA_LOG_ERROR("Error registering with GCM: status_code=%d",
                   request_status);
    iota_http_backoff_state_increase_count(
        &cloud->gcm_backoff, kIotaWeaveCloudGcmBackoffMaxIntervalSeconds,
        cloud->providers->time);
    iota_gcm_state_set_unknown(&cloud->gcm_fsm);
    return 0;
  }

  if (!is_iota_http_success(response)) {
    IOTA_LOG_ERROR("Error registering with GCM: status_code=%d response=%s",
                   response->http_status_code,
                   iota_buffer_str_ptr(&response->data_buf));
    iota_http_backoff_state_increase_count(
        &cloud->gcm_backoff, kIotaWeaveCloudGcmBackoffMaxIntervalSeconds,
        cloud->providers->time);
    iota_gcm_state_set_unknown(&cloud->gcm_fsm);
    return iota_buffer_get_length(&response->data_buf);
  }

  IotaConstBuffer result_bytes =
      iota_const_buffer_from_buffer(&response->data_buf);

  IotaConstBuffer gcm_registration_id;
  if (!iota_gcm_get_gcm_registration_id_(&result_bytes, &gcm_registration_id)) {
    iota_http_backoff_state_increase_count(
        &cloud->gcm_backoff, kIotaWeaveCloudGcmBackoffMaxIntervalSeconds,
        cloud->providers->time);
    iota_gcm_state_set_unknown(&cloud->gcm_fsm);
    return iota_buffer_get_length(&response->data_buf);
  }

  IotaStatus settings_status = iota_settings_set_gcm_registration_id(
      cloud->settings, &gcm_registration_id);

  if (!is_iota_status_success(settings_status)) {
    iota_http_backoff_state_increase_count(
        &cloud->gcm_backoff, kIotaWeaveCloudGcmBackoffMaxIntervalSeconds,
        cloud->providers->time);
    iota_gcm_state_set_unknown(&cloud->gcm_fsm);
    return iota_buffer_get_length(&response->data_buf);
  }

  iota_http_backoff_state_set_success(&cloud->gcm_backoff);
  iota_http_backoff_state_set_success(&cloud->poll_backoff);
  iota_gcm_state_set_disconnected(&cloud->gcm_fsm);
  IOTA_LOG_INFO("Registering with GCM succeeded");

  iota_weave_cloud_device_set_channel_type(cloud,
                                           kIotaWeaveCloudDeviceChannelTypeGcm);

  return iota_buffer_get_length(&response->data_buf);
}

IotaStatus iota_gcm_register(IotaWeaveCloud* cloud) {
  IOTA_LOG_INFO("Registering with GCM");

  IotaConstBuffer url_parts[] = {
      iota_const_buffer_from_string(kGcmRootUrl),
      iota_const_buffer_from_string(kGcmRegisterPath),
  };

  IotaHttpFormValue values[] = {
      iota_http_form_value(kGcmAuthorizedEntityName, kGcmSenderId),
  };

  iota_buffer_reset(&cloud->scratch_buf);
  if (!iota_http_form_encode(values, iota_http_form_value_count(sizeof(values)),
                             &cloud->scratch_buf)) {
    IOTA_LOG_ERROR(
        "GCM register: Failed to encode registration request for authorized "
        "entity: %s",
        kGcmSenderId);
    return kIotaStatusGcmRegistrationRequestCreationFailed;
  }

  iota_gcm_state_set_registration_pending(&cloud->gcm_fsm);
  return iota_weave_cloud_send_without_oauth(
      kIotaHttpMethodPost, kIotaHttpContentTypeFormUrlEncoded, cloud, url_parts,
      sizeof(url_parts) / sizeof(url_parts[0]), NULL, NULL, 0,
      &cloud->scratch_buf, false /* status_only */, iota_gcm_handle_register_);
}

static IotaConstBuffer iota_gcm_get_message_id_(IotaJsonContext* json_context,
                                                int payload_id) {
  IotaConstBuffer message_id_buf = {};
  IotaField fields[] = {
      iota_field_byte_array(kGcmMessageIdName, &message_id_buf,
                            kIotaFieldOptional),
  };
  IotaStatus scan_status = iota_scan_json(
      json_context, fields, iota_field_count(sizeof(fields)), payload_id);
  if (!is_iota_status_success(scan_status)) {
    IOTA_LOG_ERROR("GCM connect: Failed to find message ID in JSON object in:");
    IOTA_LOG_LINES_ERROR(json_context->json);
    return iota_const_buffer(NULL, 0);
  }
  return message_id_buf;
}

static int iota_gcm_scan_data_field_(IotaJsonContext* json_context,
                                     int payload_id) {
  int data_index = -1;
  IotaField data_fields[] = {
      iota_field_index(kGcmDataName, &data_index, kIotaFieldOptional),
  };

  IotaStatus scan_status =
      iota_scan_json(json_context, data_fields,
                     iota_field_count(sizeof(data_fields)), payload_id);
  if (!is_iota_status_success(scan_status)) {
    IOTA_LOG_ERROR("GCM connect: Failed to scan for 'data' field. Status: %d",
                   scan_status);
    IOTA_LOG_LINES_ERROR(json_context->json);
  }
  return data_index;
}

static IotaGcmPayloadType iota_gcm_determine_payload_type_(
    IotaJsonContext* json_context,
    int payload_id) {
  // Check for an empty GCM payload, i.e., {}
  if (json_context->tokens[payload_id].size == 0) {
    return kIotaGcmPayloadTypeEmpty;
  }

  // Scan for a GCM control message, which looks like:
  // {"message_type":"control","control_type":"CONNECTION_DRAINING"}
  IotaConstBuffer control_type_buf = {};
  IotaConstBuffer message_type_buf = {};
  IotaField control_fields[] = {
      iota_field_byte_array("message_type", &message_type_buf,
                            kIotaFieldOptional),
      iota_field_byte_array("control_type", &control_type_buf,
                            kIotaFieldOptional),
  };

  iota_scan_json(json_context, control_fields,
                 iota_field_count(sizeof(control_fields)), payload_id);

  if (iota_const_buffer_strcmp(&message_type_buf, "control") == 0 &&
      iota_const_buffer_strcmp(&control_type_buf, "CONNECTION_DRAINING") == 0) {
    return kIotaGcmPayloadTypeConnectionDraining;
  }

  int data_index = iota_gcm_scan_data_field_(json_context, payload_id);

  if (data_index >= 0) {
    return kIotaGcmPayloadTypeWeaveNotification;
  }

  return kIotaGcmPayloadTypeUnknown;
}

static IotaGcmNotificationType iota_gcm_determine_notification_type_(
    IotaJsonContext* json_context,
    IotaWeaveCloud* cloud) {
  IotaConstBuffer kind_buf = {};
  IotaConstBuffer type_buf = {};
  IotaField type_fields[] = {
      iota_field_byte_array(kGcmKindName, &kind_buf, kIotaFieldRequired),
      iota_field_byte_array(kGcmTypeName, &type_buf, kIotaFieldRequired),
  };
  IotaStatus scan_status = iota_scan_json(
      json_context, type_fields, iota_field_count(sizeof(type_fields)), 0);
  if (!is_iota_status_success(scan_status)) {
    IOTA_LOG_ERROR("GCM connect: Failed to scan Weave notification:");
    IOTA_LOG_LINES_ERROR(json_context->json);
    return kIotaGcmNotificationTypeUnknown;
  }
  if (iota_const_buffer_strcmp(&kind_buf, kGcmWeaveNotification) == 0 &&
      iota_const_buffer_strcmp(&type_buf, kGcmCommandCreated) == 0) {
    return kIotaGcmNotificationTypeCommandCreated;
  }
  // TODO(awolter): Add further parsing and handling for COMMAND_CANCELLED and
  // COMMAND_EXPIRED GCM notifications.
  if (iota_const_buffer_strcmp(&kind_buf, kGcmWeaveNotification) == 0 &&
      iota_const_buffer_strcmp(&type_buf, kGcmCommandCancelled) == 0) {
    return kIotaGcmNotificationTypeCommandCancelled;
  }
  if (iota_const_buffer_strcmp(&kind_buf, kGcmWeaveNotification) == 0 &&
      iota_const_buffer_strcmp(&type_buf, kGcmCommandExpired) == 0) {
    return kIotaGcmNotificationTypeCommandExpired;
  }
  if (iota_const_buffer_strcmp(&kind_buf, kGcmWeaveNotification) == 0 &&
      iota_const_buffer_strcmp(&type_buf, kGcmDeviceDeleted) == 0) {
    IotaConstBuffer device_id_buf = {};
    IotaField device_id_fields[] = {
        iota_field_byte_array(kGcmDeviceId, &device_id_buf, kIotaFieldOptional),
    };
    scan_status = iota_scan_json(json_context, device_id_fields,
                                 iota_field_count(sizeof(device_id_fields)), 0);
    if (!is_iota_status_success(scan_status)) {
      IOTA_LOG_ERROR(
          "GCM connect: Failed to find device ID in Weave notification:");
      IOTA_LOG_LINES_ERROR(json_context->json);
      return kIotaGcmNotificationTypeUnknown;
    }
    if (iota_const_buffer_strcmp(&device_id_buf, cloud->settings->device_id) !=
        0) {
      IOTA_LOG_ERROR(
          "GCM connect: Device ID mismatch in Weave notification. Received "
          "deviceId:");
      IOTA_LOG_LINES_ERROR(device_id_buf);
      IOTA_LOG_ERROR("but cloud->settings->device_id is: %s",
                     cloud->settings->device_id);
      return kIotaGcmNotificationTypeUnknown;
    }
    return kIotaGcmNotificationTypeDeviceDeleted;
  }
  if (iota_const_buffer_strcmp(&kind_buf, kGcmWeaveNotification) == 0 &&
      iota_const_buffer_strcmp(&type_buf, kGcmDeviceAclUpdated) == 0) {
    IotaConstBuffer device_id_buf = {};
    IotaField device_id_fields[] = {
        iota_field_byte_array(kGcmDeviceId, &device_id_buf, kIotaFieldOptional),
    };
    scan_status = iota_scan_json(json_context, device_id_fields,
                                 iota_field_count(sizeof(device_id_fields)), 0);
    if (!is_iota_status_success(scan_status)) {
      IOTA_LOG_ERROR(
          "GCM connect: Failed to find device ID in Weave notification:");
      IOTA_LOG_LINES_ERROR(json_context->json);
      return kIotaGcmNotificationTypeUnknown;
    }
    if (iota_const_buffer_strcmp(&device_id_buf, cloud->settings->device_id) !=
        0) {
      IOTA_LOG_ERROR(
          "GCM connect: Device ID mismatch in Weave notification. Received "
          "deviceId:");
      IOTA_LOG_LINES_ERROR(device_id_buf);
      IOTA_LOG_ERROR("but cloud->settings->device_id is: %s",
                     cloud->settings->device_id);
      return kIotaGcmNotificationTypeUnknown;
    }
    return kIotaGcmNotificationTypeDeviceAclUpdated;
  }

  return kIotaGcmNotificationTypeUnknown;
}

static bool iota_gcm_extract_weave_notification_(IotaJsonContext* json_context,
                                                 int payload_id,
                                                 IotaBuffer* dest) {
  int data_index = iota_gcm_scan_data_field_(json_context, payload_id);

  IotaConstBuffer key = {};
  IotaField data_table[] = {
      iota_field_byte_array(kGcmKeyName, &key, kIotaFieldRequired),
      iota_field_string(kGcmValueName, (char*)dest->bytes, kIotaFieldRequired,
                        dest->capacity),
  };

  IotaStatus status = iota_scan_json(json_context, data_table,
                          iota_field_count(sizeof(data_table)),
                          data_index + 1);

  // We must set the length manually because iota_field_string() doesn't know
  // the string is part of an IotaBuffer.
  iota_buffer_set_length(dest, strnlen((char*)dest->bytes, dest->capacity));

  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR(
        "GCM connect: Failed to find key/value pair in data. Status: %d",
        status);
    IOTA_LOG_LINES_ERROR(json_context->json);
    return false;
  }

  if (iota_const_buffer_strcmp(&key, kGcmNotification) != 0) {
    IOTA_LOG_ERROR(
        "GCM connect: Failed to find notification in key/value. Status: %d",
        status);
    IOTA_LOG_LINES_ERROR(json_context->json);
    return false;
  }

  return true;
}

static bool iota_gcm_extract_command_(IotaJsonContext* json_context,
                                      IotaConstBuffer* command_json) {
  IotaField command_table[] = {
      iota_field_byte_array(kGcmCommandName, command_json, kIotaFieldRequired),
  };

  IotaStatus status = iota_scan_json(
      json_context, command_table, iota_field_count(sizeof(command_table)), 0);

  if (!is_iota_status_success(status)) {
    IOTA_LOG_ERROR("GCM connect: Failed to find command JSON. Status: %d",
                   status);
    IOTA_LOG_LINES_ERROR(json_context->json);
    return false;
  }

  return true;
}

static void get_command_id_(const IotaConstBuffer* command_json,
                            IotaBuffer* result_buf) {
  IotaTraitCommandContext command_context;
  IotaStatus parse_status =
      iota_trait_command_context_parse_json(&command_context, command_json);
  if (!is_iota_status_success(parse_status)) {
    return;
  }
  iota_buffer_append_const_buffer(result_buf, &command_context.command_id);
}

static IotaStatus iota_gcm_process_gcm_json_object_(
    IotaWeaveCloud* cloud,
    IotaJsonContext* json_context,
    int payload_id) {
  IotaGcmPayloadType gcm_payload_type =
      iota_gcm_determine_payload_type_(json_context, payload_id);
  switch (gcm_payload_type) {
    case kIotaGcmPayloadTypeUnknown: {
      IOTA_LOG_ERROR("GCM connect: Could not determine payload type for: ");
      IOTA_LOG_LINES_ERROR(json_context->json);
      // Try to ack the message, even though we don't know what type it is, so
      // GCM won't redeliver it.
      IotaConstBuffer gcm_message_id_buffer =
          iota_gcm_get_message_id_(json_context, payload_id);
      if (gcm_message_id_buffer.length > 0) {
        iota_gcm_ack_enqueue(&gcm_message_id_buffer, cloud);
      }
      break;
    }
    case kIotaGcmPayloadTypeEmpty: {
      // No-op. GCM periodically sends empty payloads to keep the connection
      // alive.
      IOTA_LOG_DEBUG("GCM connect: Ignoring empty GCM payload.");
      break;
    }
    case kIotaGcmPayloadTypeConnectionDraining: {
      // When GCM sends a CONNECTION_DRAINING payload
      IOTA_LOG_DEBUG("GCM connect: Got CONNECTION_DRAINING message.");
      iota_gcm_state_set_connection_draining(&cloud->gcm_fsm);
      break;
    }
    case kIotaGcmPayloadTypeWeaveNotification: {
      IotaConstBuffer gcm_message_id_buffer =
          iota_gcm_get_message_id_(json_context, payload_id);
      iota_gcm_ack_enqueue(&gcm_message_id_buffer, cloud);

      iota_buffer_reset(&cloud->scratch_buf);
      IotaBuffer* weave_notification_buf = &cloud->scratch_buf;
      if (!iota_gcm_extract_weave_notification_(json_context, payload_id,
                                                weave_notification_buf)) {
        IOTA_LOG_ERROR(
            "GCM connect: Failed to extract Weave notification from:");
        IOTA_LOG_LINES_ERROR(json_context->json);
        return kIotaStatusGcmNotificationParseError;
      }

      IotaConstBuffer weave_notification_const_buf =
          iota_const_buffer_from_buffer(weave_notification_buf);
      IOTA_LOG_DEBUG("GCM connect: Got Weave notification:");
      IOTA_LOG_LINES_DEBUG(weave_notification_const_buf);

      // Re-use the outer parsing context as it is no longer needed and we can
      // save the stack.
      IotaJsonContext* notification_json_context = json_context;
      // To throw off any other uses of the original pointer.
      json_context = NULL;
      IotaStatus notification_tokenize_status = iota_tokenize_json(
          notification_json_context, &weave_notification_const_buf);

      if (!is_iota_status_success(notification_tokenize_status)) {
        IOTA_LOG_ERROR("GCM connect: Failed to tokenize Weave notification:");
        IOTA_LOG_LINES_ERROR(weave_notification_const_buf);
        IOTA_LOG_ERROR("GCM connect: Status: %d", notification_tokenize_status);
        return kIotaStatusGcmNotificationParseError;
      }

      IotaGcmNotificationType gcm_notification_type =
          iota_gcm_determine_notification_type_(notification_json_context,
                                                cloud);

      switch (gcm_notification_type) {
        case kIotaGcmNotificationTypeCommandCreated: {
          // Check whether we can re-synchronize the queue.
          if (iota_weave_local_command_queue_coalesced_and_matches(
                  cloud->command_queue,
                  cloud->gcm_fsm.latest_notified_command_id)) {
            cloud->gcm_fsm.queue_desynchronized = false;
            IOTA_LOG_INFO("GCM and command queue synchronized");
          }

          IotaConstBuffer command_json = {};
          if (!iota_gcm_extract_command_(notification_json_context,
                                         &command_json)) {
            return kIotaStatusGcmNotificationParseError;
          }

          if (cloud->gcm_fsm.queue_desynchronized ||
              !IOTA_GCM_DISPATCH_COMMANDS_FROM_PAYLOAD) {
            IOTA_LOG_INFO("Requesting command queue query.");
            IotaBuffer latest_command_id_buf = iota_buffer(
                (uint8_t*)cloud->gcm_fsm.latest_notified_command_id, 0,
                sizeof(cloud->gcm_fsm.latest_notified_command_id) - 1);
            get_command_id_(&command_json, &latest_command_id_buf);
            iota_weave_local_command_queue_request_query(cloud->command_queue);
          } else {
            if (!iota_weave_local_command_queue_has_available_space(
                    cloud->command_queue)) {
              // TODO(jmccullough): Recover queue synchronization.
              iota_weave_local_command_queue_request_query(
                  cloud->command_queue);
              cloud->gcm_fsm.queue_desynchronized = true;
              return kIotaStatusWeaveLocalCommandQueueFull;
            }
            IotaStatus dispatch_status =
                iota_weave_cloud_dispatch_from_gcm(cloud, &command_json);
            if (!is_iota_status_success(dispatch_status)) {
              IOTA_LOG_ERROR("GCM connect: Failed to dispatch command:");
              IOTA_LOG_LINES_ERROR(command_json);
              IOTA_LOG_ERROR("GCM connect: Status: %d", dispatch_status);
              return dispatch_status;
            }
          }
          break;
        }
        case kIotaGcmNotificationTypeCommandCancelled: {
          IOTA_LOG_INFO("GCM connect: Command cancelled not supported");
          // TODO(awolter): Handle command cancelled
          break;
        }
        case kIotaGcmNotificationTypeCommandExpired: {
          IOTA_LOG_INFO("GCM connect: Command expired not supported");
          // TODO(awolter): Handle command expired
          break;
        }
        case kIotaGcmNotificationTypeDeviceDeleted: {
          cloud->state = kIotaWeaveCloudStateWipeout;
          break;
        }
        case kIotaGcmNotificationTypeDeviceAclUpdated: {
          IOTA_LOG_INFO("GCM connect: Device ACL updated");
          break;
        }
        case kIotaGcmNotificationTypeUnknown:
        default: {
          IOTA_LOG_ERROR(
              "GCM connect: Could not determine notification type for: ");
          IOTA_LOG_LINES_ERROR(notification_json_context->json);
          break;
        }
      }

      iota_buffer_reset(&cloud->scratch_buf);
      break;
    }
  }
  return kIotaStatusSuccess;
}

static void iota_gcm_process_payload_(IotaWeaveCloud* cloud,
                                      IotaConstBuffer* payload) {
  // The GCM payload format is [[<integer counter>,[<actual JSON object>]]]. For
  // example, the first (empty) message GCM sends is [[0,[{}]]]. We are
  // interested in only the actual JSON object. The nested arrays and integer
  // counter are not relevant.
  IotaJsonContext json_context;
  IotaStatus tokenize_status = iota_tokenize_json(&json_context, payload);
  if (!is_iota_status_success(tokenize_status)) {
    IOTA_LOG_ERROR("GCM connect: Failed to tokenize JSON payload. Status: %d",
                   tokenize_status);
    IOTA_LOG_LINES_ERROR(*payload);
    return;
  }

  int outer_index1 = iota_get_ith_array_element(&json_context, 0, 0);
  int outer_index2 = iota_get_ith_array_element(&json_context, 1, outer_index1);
  int object_index = iota_get_ith_array_element(&json_context, 0, outer_index2);

  if (object_index < 0) {
    IOTA_LOG_ERROR("GCM connect: Failed to find JSON in:");
    IOTA_LOG_LINES_ERROR(*payload);
    return;
  }

  IotaStatus process_status =
      iota_gcm_process_gcm_json_object_(cloud, &json_context, object_index);
  if (!is_iota_status_success(process_status)) {
    IOTA_LOG_ERROR("GCM: processing error %d", process_status);
  }
}

static bool iota_gcm_extract_and_process_json_payloads_(
    IotaWeaveCloud* cloud,
    IotaBuffer* response_data,
    size_t* processed_length) {
  IotaConstBuffer remaining = iota_const_buffer_from_buffer(response_data);
  *processed_length = 0;
  while (!is_iota_const_buffer_null(&remaining)) {
    const char* bytes;
    size_t length;
    iota_const_buffer_get_bytes(&remaining, (const uint8_t**)&bytes, &length);
    if (length <= 0) {
      IOTA_LOG_ERROR("GCM connect: Remaining length: %d from bytes: ",
                     (int)length);
      IOTA_LOG_LINES_ERROR(remaining);
      return false;
    }

    // GCM messages are of the form
    // <gcm_payload_length><newline><gcm_payload_body>
    // e.g.,
    // 100\n[[0,[{"message_id":...}]]]
    char* newline;
    int gcm_payload_length = strtol(bytes, &newline, 10);
    if (gcm_payload_length <= 0) {
      IOTA_LOG_ERROR(
          "GCM connect: Failed to parse response data length: %d from bytes: ",
          gcm_payload_length);
      IOTA_LOG_LINES_ERROR(remaining);
      return false;
    }
    int gcm_payload_body_offset = newline - bytes + 1;
    if (gcm_payload_body_offset <= 0) {
      IOTA_LOG_ERROR(
          "GCM connect: Couldn't find offset for %d-byte payload in :",
          gcm_payload_length);
      IOTA_LOG_LINES_ERROR(remaining);
      return false;
    }
    int gcm_body_length = gcm_payload_body_offset + gcm_payload_length;
    if (gcm_body_length > length) {
      IOTA_LOG_ERROR(
          "GCM connect: Claimed message payload size %d too big for its buffer "
          "size %d.",
          gcm_body_length, (int)length);
      return true;
    }

    IotaConstBuffer gcm_payload_body = iota_const_buffer_slice(
        &remaining, gcm_payload_body_offset, gcm_payload_length);

    if (is_iota_const_buffer_null(&gcm_payload_body)) {
      IOTA_LOG_ERROR(
          "GCM connect: Failed to extract payload. Ignoring message.");
      return false;
    }

    IOTA_LOG_DEBUG("GCM connect: Received %d-byte payload:",
                   (int)gcm_payload_body.length);
    IOTA_LOG_LINES_DEBUG(gcm_payload_body);

    iota_gcm_process_payload_(cloud, &gcm_payload_body);

    iota_const_buffer_consume(&remaining, gcm_body_length);
    *processed_length =
        iota_buffer_get_length(response_data) - remaining.length;
  }
  return true;
}

static void iota_gcm_handle_connect_failure_(IotaWeaveCloud* cloud) {
  iota_http_backoff_state_increase_count(
      &cloud->gcm_backoff, kIotaWeaveCloudGcmBackoffMaxIntervalSeconds,
      cloud->providers->time);
  iota_gcm_state_set_disconnected(&cloud->gcm_fsm);
}

static ssize_t iota_gcm_handle_connect_stream_(IotaStatus request_status,
                                               IotaHttpClientResponse* response,
                                               void* user_data) {
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;

  // Fail fast if the there are any errors.
  // Returning -1 will cause a GCM reconnect (which will cause a command queue
  // poll).

  if (!is_iota_status_success(request_status)) {
    IOTA_LOG_ERROR("GCM connect request error: status_code=%d", request_status);
    iota_gcm_handle_connect_failure_(cloud);
    return -1;
  }

  if (!is_iota_http_success(response)) {
    IOTA_LOG_ERROR("GCM connect response error: status_code=%d",
                   response->http_status_code);
    IOTA_LOG_LINES_ERROR(iota_const_buffer_from_buffer(&response->data_buf));
    iota_http_backoff_state_increase_count(
        &cloud->gcm_backoff, kIotaWeaveCloudGcmBackoffMaxIntervalSeconds,
        cloud->providers->time);
    if (is_iota_http_auth_failure(response)) {
      iota_gcm_state_set_unknown(&cloud->gcm_fsm);
    } else {
      iota_gcm_state_set_disconnected(&cloud->gcm_fsm);
    }
    return -1;
  }

  if (response->truncated) {
    IOTA_LOG_ERROR("GCM connect error: response has been truncated.");
    IOTA_LOG_LINES_ERROR(iota_const_buffer_from_buffer(&response->data_buf));
    iota_gcm_handle_connect_failure_(cloud);
    return -1;
  }

  // Populated by extract_and_process_json_payloads, then returned to the httpc
  // provider.
  size_t processed_length;
  if (!iota_gcm_extract_and_process_json_payloads_(cloud, &response->data_buf,
                                                   &processed_length)) {
    IOTA_LOG_ERROR("GCM connect error: failed to parse json payload.");
    iota_gcm_handle_connect_failure_(cloud);
    return -1;
  }

  // Keep the connection marked as healthy.
  if (response->request_id == cloud->gcm_fsm.current_request_id) {
    iota_http_backoff_state_set_success(&cloud->gcm_backoff);
    iota_http_backoff_state_set_success(&cloud->poll_backoff);
  }

  if (cloud->gcm_fsm.state == kIotaGcmConnectionPending) {
    iota_gcm_state_set_connected(&cloud->gcm_fsm);
  }

  return processed_length;
}

static ssize_t iota_gcm_handle_connect_complete_(
    IotaStatus request_status,
    IotaHttpClientResponse* response,
    void* user_data) {
  IotaWeaveCloud* cloud = (IotaWeaveCloud*)user_data;

  if (!is_iota_status_success(request_status)) {
    IOTA_LOG_ERROR("GCM connect request error: status_code=%d", request_status);
    iota_gcm_handle_connect_failure_(cloud);
    return 0;
  }

  IOTA_LOG_DEBUG("GCM connect: Response completed with status code: %d",
                 response->http_status_code);

  if (!is_iota_http_success(response)) {
    IOTA_LOG_ERROR("GCM connect response error: status_code=%d response=%s",
                   response->http_status_code,
                   iota_buffer_str_ptr(&response->data_buf));
  }

  bool is_current_connection =
      (response->request_id == cloud->gcm_fsm.current_request_id);
  // If we have not initiated a new connection (as identified by the request_id)
  // in response to a drain, then the gcm protocol is in error and we backoff
  // and reconnect later.
  if (is_current_connection) {
    if (is_iota_http_success(response)) {
      IOTA_LOG_WARN("GCM disconnect without drain");
    }
    iota_gcm_handle_connect_failure_(cloud);
  }

  return iota_buffer_get_length(&response->data_buf);
}

IotaStatus iota_gcm_connect(IotaWeaveCloud* cloud) {
  IOTA_LOG_INFO("Connecting to GCM");

  IotaHttpFormValue registration_value =
      iota_http_form_value(kGcmTokenName, cloud->settings->gcm_registration_id);

  char url_bytes[IOTA_GCM_URL_BUFFER_LEN] = {};
  // Leave space for the trailing \0
  IotaBuffer url_buf =
      iota_buffer((uint8_t*)url_bytes, 0, sizeof(url_bytes) - 1);

  IotaConstBuffer url_parts[] = {
      iota_const_buffer_from_string(kGcmRootUrl),
      iota_const_buffer_from_string(kGcmConnectPath),
  };

  IotaStatus url_status =
      iota_http_build_url(url_parts, sizeof(url_parts) / sizeof(url_parts[0]),
                          NULL, &registration_value, 1, &url_buf);
  if (!is_iota_status_success(url_status)) {
    return url_status;
  }

  IOTA_LOG_INFO("Sending GCM connect request to url: %s", url_bytes);

  IotaHttpClientRequest request = (IotaHttpClientRequest){
      .method = kIotaHttpMethodGet,
      .url = url_bytes,
      .final_callback = iota_gcm_handle_connect_complete_,
      .stream_response_callback = iota_gcm_handle_connect_stream_,
      .user_data = cloud,
      .timeout = kGcmConnectInactivityTimeout};

  iota_gcm_state_set_connection_pending(&cloud->gcm_fsm);
  return cloud->providers->httpc->send_request(
      cloud->providers->httpc, &request, &cloud->gcm_fsm.current_request_id);
}
