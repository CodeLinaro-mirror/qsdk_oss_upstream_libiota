# VolumeSetting Trait

Trait ID: 0x00010011

## States

| State | Type | Comments |
| ----- | ---- | -------- |
| volume| Int32 (0 - 100)| **Required**<br><br>Current volume setting.|
| muted| Bool| **Required**<br><br>Whether or not the volume is muted.|
**Note:** No structs defined for this trait.<br>
**Note:** No enums defined for this trait.<br>
## Commands

### SetConfig
| Command Parameter | Type | Comments |
| ----------------- | ---- | -------- |
| volume| Int32 (0 - 100)| **Optional**<br><br>Current volume setting.|
| muted| Bool| **Optional**<br><br>Whether or not the volume is muted.|
<br>

**Note:** No results defined for this command.<br>
## Errors

| Number | Error | Comments |
| ------ | ----- | -------- |
| 1| UNEXPECTED_ERROR| An unexpected error was encountered while changing the state.|
| 2| VALUE_OUT_OF_RANGE| The requested value was out of the expected range.|
| 4| INVALID_STATE| The combination of values provided is not valid.|

