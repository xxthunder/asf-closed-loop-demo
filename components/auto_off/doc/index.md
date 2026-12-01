# Software Detailed Design

This module switches the light off after a period without user activity.
The period is `CONFIG_AUTO_OFF_TIMEOUT` seconds. The module runs once per OS task tick
(`CONFIG_OS_TASK_PERIOD` milliseconds), right after the power signal processing.

## Module Header

```c
#include "auto_off.h"
#include "rte.h"
```

## Function Description

```c
void autoOff(void)
```

```{spec} Count inactivity while the light is on
:id: SWDD_AO-001
:refines: SWARCH_001, REQ_39
:integrity: QM

If there is no user activity and the power state is POWER_STATE_ON, the function shall add one tick to the inactivity count.
If there is no user activity and the power state is not POWER_STATE_ON, the function shall set the inactivity count to 0.
```

```{spec} Switch off at the timeout
:id: SWDD_AO-002
:refines: SWARCH_001, REQ_39
:integrity: QM

When the inactivity count reaches CONFIG_AUTO_OFF_TIMEOUT * 1000 / CONFIG_OS_TASK_PERIOD ticks, the function shall set the power state to POWER_STATE_OFF and the inactivity count to 0.
```

```{spec} Detect user activity
:id: SWDD_AO-003
:refines: SWARCH_001, REQ_40
:integrity: QM

A power key event, or the Up or Down key pressed, in the current tick is user activity.
On user activity, the function shall set the inactivity count to 0.
A held Up or Down key is activity in each tick.
```

```{spec} Report the auto-off state
:id: SWDD_AO-004
:refines: SWARCH_001, REQ_59
:integrity: QM

When SWDD_AO-002 switches the light off, the function shall set the auto-off state to TRUE.
On the first user activity after that, the function shall set the auto-off state to FALSE.
The function shall not set the auto-off state in any other case.
```

## Function Flow

```{mermaid}
graph TD
   Start[Start]
   Activity{Power key event, Up or Down pressed?}
   WasAutoOff{Auto-off state TRUE?}
   ClearState[Set auto-off state to FALSE]
   ResetActivity[Set count to 0]
   IsOn{Is power state ON?}
   ResetOff[Set count to 0]
   Count[Add one tick to count]
   Timeout{Count reached timeout?}
   SwitchOff[Set power state OFF, count to 0, auto-off state to TRUE]
   End[End]

   Start --> Activity
   Activity -->|Yes| ResetActivity --> WasAutoOff
   WasAutoOff -->|Yes| ClearState --> End
   WasAutoOff -->|No| End
   Activity -->|No| IsOn
   IsOn -->|No| ResetOff --> End
   IsOn -->|Yes| Count --> Timeout
   Timeout -->|Yes| SwitchOff --> End
   Timeout -->|No| End
```
