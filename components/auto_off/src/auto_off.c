/**
 * @file auto_off.c
 * @brief Module to switch the light off after a period without user activity.
 */

#include "auto_off.h"
#include "rte.h"

#if ((CONFIG_AUTO_OFF_TIMEOUT * 1000) % CONFIG_OS_TASK_PERIOD) != 0
#error "AUTO_OFF_TIMEOUT in milliseconds must be a multiple of OS_TASK_PERIOD, so that the timer counts the timeout exactly."
#endif

/** Number of task cycles without user activity after which the light switches off. */
#define AUTO_OFF_TIMEOUT_CYCLES (((uint32_t)CONFIG_AUTO_OFF_TIMEOUT * 1000U) / (uint32_t)CONFIG_OS_TASK_PERIOD)

/**
 * @rst
 * .. impl:: User activity
 *    :id: SWIMPL_AO-001
 *    :implements: SWDD_AO-002
 *    :fulfills: REQ_40
 * @endrst
 *
 * @brief Tells whether the user operates an input in this cycle.
 * @return TRUE if the power key was pressed or the up or down key is held, FALSE otherwise.
 */
static bool_t isUserActive(void)
{
    return ((RteGetPowerKeyPressedEvent() == TRUE) ||
            (RteIsKeyPressed(CONTROL_KEY_UP) == TRUE) ||
            (RteIsKeyPressed(CONTROL_KEY_DOWN) == TRUE))
               ? TRUE
               : FALSE;
}

/**
 * @rst
 * .. impl:: Auto Off's main function
 *    :id: SWIMPL_AO-002
 *    :implements: SWDD_AO-001, SWDD_AO-002, SWDD_AO-003, SWDD_AO-004
 *    :fulfills: REQ_39, REQ_59
 * @endrst
 *
 * @brief Switches the light off when it has been ON for the configured timeout without user activity.
 *
 * User activity restarts the timer and clears the auto off state. The timer
 * runs only while the power state is ON.
 */
void autoOff(void)
{
    static uint32_t idleCycles = 0;

    if (isUserActive() == TRUE)
    {
        idleCycles = 0;
        RteSetAutoOffState(FALSE);
    }
    else if (RteGetPowerState() == POWER_STATE_ON)
    {
        idleCycles++;
        if (idleCycles >= AUTO_OFF_TIMEOUT_CYCLES)
        {
            idleCycles = 0;
            RteSetPowerState(POWER_STATE_OFF);
            RteSetAutoOffState(TRUE);
        }
    }
    else
    {
        idleCycles = 0;
    }
}
