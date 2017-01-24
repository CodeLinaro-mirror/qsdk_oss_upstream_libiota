# VideoInputs Trait

Trait ID: 0x00010012

The VideoInputs trait represents a list of available video inputs. 

Devices supporting this trait should define the list of available inputs 
as InputConfig records in the input_config state.  Each InputConfig record 
includes the input type, a per-type index, a free form label, and a 
capability flag that determines whether or not the free form label can be 
changed via the SetConfig command. 

The current input should be reflected in the current_input state.

## States

| State | Type | Comments |
| ----- | ---- | -------- |
| current_input| uInt32| **Required**<br><br>The active video input.|
| input_list| [InputState](#InputState-struct)[ ]| **Required**<br><br>The list of supported video inputs.|

## Structs

### InputConfig struct

| Struct field | Type | Comments |
| ------------ | ---- | -------- |
| array_index| uInt32| **Required**<br><br>Zero-based array index of the VideoInput struct to change.|
| label| String| **Optional**<br><br>Freeform string label to associate with this input.|

### InputState struct

| Struct field | Type | Comments |
| ------------ | ---- | -------- |
| label| String| **Required**<br><br>Freeform string label to associate with this input.|
| supports_label_writes| Bool| **Required**<br><br>True if the label of this input can be overwritten by the SetConfig commands.|
| type| [InputType](#InputType)| **Required**<br><br>The type of this input.|
| type_index| uInt32 (> 1)| **Required**<br><br>One-based index per VideoInputType, so that the user can distinguish HDMI 1 from HDMI 2, regardless of the label.|

## Enums

### InputType

| Number | Enum field | Comments |
| ------ | ---------- | -------- |
| 0| UNKNOWN| The value received is not defined in this enumeration.|
| 1| OTHER| Something not in this list.|
| 2| COMPONENT| Three cable analog component video.|
| 3| COMPOSITE| Single cable analog composite video.|
| 4| DVI| Digital Visual Interface.|
| 5| HDMI| High Definition Multimedia Interface.|
| 6| RGB| Three cable RGB, VGA D-Sub, or similar.|
| 7| SVIDEO| Super-Video.|
| 8| TUNER| Internal RF Tuner.|
| 9| USB| USB-C or similar.|

## Commands

### SetConfig

| Command Parameter | Type | Comments |
| ----------------- | ---- | -------- |
| current_input| uInt32| **Optional**<br><br>Zero-based active video input, as in index into the input_list array in the State struct.|
| input_list| [InputConfig](#InputConfig-struct)[ ]| **Optional**<br><br>Zero or more InputConfigs representing changes to the input_list array in the State struct.|

## Errors

| Number | Error | Comments |
| ------ | ----- | -------- |
| 1| UNEXPECTED_ERROR| An unexpected error was encountered.|
| 2| VALUE_OUT_OF_RANGE| The requested value was out of the expected range.|
| 4| INVALID_STATE| The combination of values provided is not valid.|

