/**
 * @file
 */

#include <gtest/gtest.h>
using namespace testing;

extern "C"
{
#include "autoconf.h"
#include "auto_off.h"
}

#include "mockup_components_auto_off.h"

namespace
{

/* Number of autoOff() calls (OS task ticks) without activity until the light goes off. */
constexpr int kTimeoutTicks = CONFIG_AUTO_OFF_TIMEOUT * 1000 / CONFIG_OS_TASK_PERIOD;

/* Set the RTE inputs and call autoOff() the given number of times. */
void tick(NiceMock<class_mockup> &mock, PowerState power, bool_t powerEvent, bool_t up, bool_t down, int times = 1)
{
    ON_CALL(mock, RteGetPowerState()).WillByDefault(Return(power));
    ON_CALL(mock, RteGetPowerKeyPressedEvent()).WillByDefault(Return(powerEvent));
    ON_CALL(mock, RteIsKeyPressed(CONTROL_KEY_UP)).WillByDefault(Return(up));
    ON_CALL(mock, RteIsKeyPressed(CONTROL_KEY_DOWN)).WillByDefault(Return(down));
    for (int i = 0; i < times; i++)
    {
        autoOff();
    }
}

/* Bring the static count and auto-off state of the component into a known state:
 * one call with the light off and Up pressed sets the count to 0 and clears the auto-off state. */
void startFresh(NiceMock<class_mockup> &mock)
{
    tick(mock, POWER_STATE_OFF, FALSE, TRUE, FALSE);
    Mock::VerifyAndClearExpectations(&mock);
}

/* Expect that the next call switches the light off. */
void expectSwitchOffOnNextTick(NiceMock<class_mockup> &mock)
{
    EXPECT_CALL(mock, RteSetPowerState(POWER_STATE_OFF)).Times(1);
    tick(mock, POWER_STATE_ON, FALSE, FALSE, FALSE);
    Mock::VerifyAndClearExpectations(&mock);
}

/* Run one timer period minus one tick with the light on and no activity: no switch off. */
void runAlmostToTimeout(NiceMock<class_mockup> &mock)
{
    EXPECT_CALL(mock, RteSetPowerState(_)).Times(0);
    tick(mock, POWER_STATE_ON, FALSE, FALSE, FALSE, kTimeoutTicks - 1);
    Mock::VerifyAndClearExpectations(&mock);
}

} // namespace

/*!
 * @rst
 *
 * .. test:: AutoOffTest.SwitchesOffAfterTimeout
 *    :id: TS_AO-001
 *    :tests: SWDD_AO-001, SWDD_AO-002, SWDD_AO-004
 *
 * @endrst
 */
TEST(AutoOffTest, SwitchesOffAfterTimeout)
{
    NiceMock<class_mockup> mock;
    startFresh(mock);

    EXPECT_CALL(mock, RteSetPowerState(_)).Times(0);
    EXPECT_CALL(mock, RteSetAutoOffState(_)).Times(0);
    tick(mock, POWER_STATE_ON, FALSE, FALSE, FALSE, kTimeoutTicks - 1);
    Mock::VerifyAndClearExpectations(&mock);

    EXPECT_CALL(mock, RteSetPowerState(POWER_STATE_OFF)).Times(1);
    EXPECT_CALL(mock, RteSetAutoOffState(TRUE)).Times(1);
    tick(mock, POWER_STATE_ON, FALSE, FALSE, FALSE);
}

/*!
 * @rst
 *
 * .. test:: AutoOffTest.DoesNotCountWhileLightIsOff
 *    :id: TS_AO-002
 *    :tests: SWDD_AO-001
 *
 * @endrst
 */
TEST(AutoOffTest, DoesNotCountWhileLightIsOff)
{
    NiceMock<class_mockup> mock;
    startFresh(mock);

    EXPECT_CALL(mock, RteSetPowerState(_)).Times(0);
    tick(mock, POWER_STATE_ON, FALSE, FALSE, FALSE, kTimeoutTicks - 1);
    tick(mock, POWER_STATE_OFF, FALSE, FALSE, FALSE);
    tick(mock, POWER_STATE_ON, FALSE, FALSE, FALSE, kTimeoutTicks - 1);
    Mock::VerifyAndClearExpectations(&mock);

    expectSwitchOffOnNextTick(mock);
}

/*!
 * @rst
 *
 * .. test:: AutoOffTest.PowerKeyEventResetsTimer
 *    :id: TS_AO-003
 *    :tests: SWDD_AO-003
 *
 * @endrst
 */
TEST(AutoOffTest, PowerKeyEventResetsTimer)
{
    NiceMock<class_mockup> mock;
    startFresh(mock);

    runAlmostToTimeout(mock);
    EXPECT_CALL(mock, RteSetPowerState(_)).Times(0);
    tick(mock, POWER_STATE_ON, TRUE, FALSE, FALSE);
    Mock::VerifyAndClearExpectations(&mock);
    runAlmostToTimeout(mock);

    expectSwitchOffOnNextTick(mock);
}

/*!
 * @rst
 *
 * .. test:: AutoOffTest.UpKeyResetsTimer
 *    :id: TS_AO-004
 *    :tests: SWDD_AO-003
 *
 * @endrst
 */
TEST(AutoOffTest, UpKeyResetsTimer)
{
    NiceMock<class_mockup> mock;
    startFresh(mock);

    runAlmostToTimeout(mock);
    EXPECT_CALL(mock, RteSetPowerState(_)).Times(0);
    tick(mock, POWER_STATE_ON, FALSE, TRUE, FALSE);
    Mock::VerifyAndClearExpectations(&mock);
    runAlmostToTimeout(mock);

    expectSwitchOffOnNextTick(mock);
}

/*!
 * @rst
 *
 * .. test:: AutoOffTest.DownKeyResetsTimer
 *    :id: TS_AO-005
 *    :tests: SWDD_AO-003
 *
 * @endrst
 */
TEST(AutoOffTest, DownKeyResetsTimer)
{
    NiceMock<class_mockup> mock;
    startFresh(mock);

    runAlmostToTimeout(mock);
    EXPECT_CALL(mock, RteSetPowerState(_)).Times(0);
    tick(mock, POWER_STATE_ON, FALSE, FALSE, TRUE);
    Mock::VerifyAndClearExpectations(&mock);
    runAlmostToTimeout(mock);

    expectSwitchOffOnNextTick(mock);
}

/*!
 * @rst
 *
 * .. test:: AutoOffTest.HeldKeyKeepsLightOn
 *    :id: TS_AO-006
 *    :tests: SWDD_AO-003
 *
 * @endrst
 */
TEST(AutoOffTest, HeldKeyKeepsLightOn)
{
    NiceMock<class_mockup> mock;
    startFresh(mock);

    EXPECT_CALL(mock, RteSetPowerState(_)).Times(0);
    tick(mock, POWER_STATE_ON, FALSE, TRUE, FALSE, 2 * kTimeoutTicks);
}

/*!
 * @rst
 *
 * .. test:: AutoOffTest.AutoOffStateClearedOnNextActivity
 *    :id: TS_AO-007
 *    :tests: SWDD_AO-004
 *
 * @endrst
 */
TEST(AutoOffTest, AutoOffStateClearedOnNextActivity)
{
    NiceMock<class_mockup> mock;
    startFresh(mock);

    EXPECT_CALL(mock, RteSetAutoOffState(TRUE)).Times(1);
    tick(mock, POWER_STATE_ON, FALSE, FALSE, FALSE, kTimeoutTicks);
    Mock::VerifyAndClearExpectations(&mock);

    EXPECT_CALL(mock, RteSetAutoOffState(_)).Times(0);
    tick(mock, POWER_STATE_OFF, FALSE, FALSE, FALSE, 3);
    Mock::VerifyAndClearExpectations(&mock);

    EXPECT_CALL(mock, RteSetAutoOffState(FALSE)).Times(1);
    tick(mock, POWER_STATE_OFF, FALSE, FALSE, TRUE);
    Mock::VerifyAndClearExpectations(&mock);

    EXPECT_CALL(mock, RteSetAutoOffState(_)).Times(0);
    tick(mock, POWER_STATE_OFF, FALSE, FALSE, TRUE);
}

/*!
 * @rst
 *
 * .. test:: AutoOffTest.NoStateReportWithoutAutoOff
 *    :id: TS_AO-008
 *    :tests: SWDD_AO-004
 *
 * @endrst
 */
TEST(AutoOffTest, NoStateReportWithoutAutoOff)
{
    NiceMock<class_mockup> mock;
    startFresh(mock);

    EXPECT_CALL(mock, RteSetAutoOffState(_)).Times(0);
    tick(mock, POWER_STATE_ON, FALSE, FALSE, FALSE, kTimeoutTicks - 1);
    tick(mock, POWER_STATE_ON, TRUE, FALSE, FALSE);
    tick(mock, POWER_STATE_ON, FALSE, TRUE, FALSE, 3);
    tick(mock, POWER_STATE_ON, FALSE, FALSE, TRUE, 3);
    tick(mock, POWER_STATE_OFF, FALSE, FALSE, FALSE, 3);
    tick(mock, POWER_STATE_ON, FALSE, FALSE, FALSE, kTimeoutTicks - 1);
}
