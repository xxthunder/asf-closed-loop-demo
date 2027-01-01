# Software Detailed Design

```{toctree}
:maxdepth: 2
:caption: Table of Contents
```

## Introduction

Auto Off switches the light off when nobody has operated it for a configured time, so that the light does not stay on all night. The time is the KConfig value `AUTO_OFF_TIMEOUT` in seconds. The component is called by its runnable `autoOff()` once per task cycle.

## Design Considerations

```{spec} Switch Off After Timeout
:id: SWDD_AO-001
:refines: SWARCH_001, REQ_39

When the light has been ON for `AUTO_OFF_TIMEOUT` seconds without user activity, Auto Off sets the power state to OFF with the RTE interface `RteSetPowerState()`. It reads the power state with `RteGetPowerState()`. The timeout is counted in task cycles of `OS_TASK_PERIOD` milliseconds. The build fails when the timeout in milliseconds is not a multiple of `OS_TASK_PERIOD`, because the timer could not count it exactly.
```

```{spec} User Activity Restarts the Timer
:id: SWDD_AO-002
:refines: SWARCH_001, REQ_40

User activity restarts the timer. A press of the power key counts once, through the event of `RteGetPowerKeyPressedEvent()`. The up and down control keys count in every task cycle in which `RteIsKeyPressed()` reports them pressed, so a held key counts as ongoing activity.
```

```{spec} Timer Runs Only While the Light Is On
:id: SWDD_AO-003
:refines: SWARCH_001, REQ_39

The timer runs only while the power state is ON. While the light is OFF, there is nothing to switch off, and the timer starts from zero when the light comes on.
```

```{spec} Auto Off State
:id: SWDD_AO-004
:refines: SWARCH_001, REQ_59

Auto Off reports its state with the RTE interface `RteSetAutoOffState()`: `TRUE` as soon as the timer has switched the light off, `FALSE` from the next user activity on. `RteGetAutoOffState()` returns the state.
```
