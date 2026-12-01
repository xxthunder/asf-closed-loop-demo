/**
 * @file auto_off.c
 * @brief Module that switches the light off after a period without user activity.
 */

#include "auto_off.h"
#include "rte.h"

/** @brief Number of OS task ticks without user activity until the light goes off. */
#define AUTO_OFF_TIMEOUT_TICKS ((uint32_t)(((uint32_t)CONFIG_AUTO_OFF_TIMEOUT * 1000u) / (uint32_t)CONFIG_OS_TASK_PERIOD))
_Static_assert(AUTO_OFF_TIMEOUT_TICKS > 0u, "AUTO_OFF_TIMEOUT must be at least one OS task period");

/** @brief Number of ticks without user activity while the light is on. */
static uint32_t inactiveTicks = 0u;

/** @brief TRUE when the timer switched the light off and no user activity followed. */
static bool_t autoOffActive = FALSE;

/**
 * @rst
 *
 * .. impl:: Auto off
 *    :id: SWIMPL_AO-001
 *    :implements: SWDD_AO-001, SWDD_AO-002, SWDD_AO-003, SWDD_AO-004
 *    :fulfills: REQ_39, REQ_40, REQ_59
 * @endrst
 */
void autoOff(void)
{
    // A power key event, or Up or Down held in this tick, counts as user activity
    bool_t userActivity = (RteGetPowerKeyPressedEvent() == TRUE) ||
                          (RteIsKeyPressed(CONTROL_KEY_UP) == TRUE) ||
                          (RteIsKeyPressed(CONTROL_KEY_DOWN) == TRUE);

    if (userActivity == TRUE)
    {
        inactiveTicks = 0u;
        if (autoOffActive == TRUE)
        {
            autoOffActive = FALSE;
            RteSetAutoOffState(FALSE);
        }
    }
    else if (RteGetPowerState() == POWER_STATE_ON)
    {
        inactiveTicks++;
        if (inactiveTicks >= AUTO_OFF_TIMEOUT_TICKS)
        {
            RteSetPowerState(POWER_STATE_OFF);
            inactiveTicks = 0u;
            autoOffActive = TRUE;
            RteSetAutoOffState(TRUE);
        }
    }
    else
    {
        // The timer runs only while the light is on
        inactiveTicks = 0u;
    }
}
