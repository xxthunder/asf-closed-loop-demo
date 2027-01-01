/**
 * @file
 */
#include <gtest/gtest.h>
#include <vector>
using namespace testing;

extern "C"
{
#include "auto_off.h"
#include "rte.h"
#include "autoconf.h"
}

#include "mockup_components_auto_off.h"

/** Number of idle task cycles until the timer switches the light off: the timeout in seconds over the task period in milliseconds. */
static const int TICKS_UNTIL_OFF = (CONFIG_AUTO_OFF_TIMEOUT * 1000) / CONFIG_OS_TASK_PERIOD;

/**
 * Runs the auto off component against an RTE mock and records what it writes.
 *
 * The light is ON and no input is active unless a test says otherwise. SetUp
 * presses the power key for one cycle, so every test starts with a fresh timer
 * and a cleared auto off state, whatever the test before left behind.
 */
class AutoOffTest : public Test
{
protected:
    NiceMock<class_mockup> mock;
    std::vector<PowerState> powerStateWrites;
    bool_t autoOffState = FALSE;

    void SetUp() override
    {
        ON_CALL(mock, RteGetPowerState()).WillByDefault(Return(POWER_STATE_ON));
        ON_CALL(mock, RteIsKeyPressed(_)).WillByDefault(Return(FALSE));
        ON_CALL(mock, RteSetPowerState(_)).WillByDefault(Invoke([this](PowerState state)
                                                                { powerStateWrites.push_back(state); }));
        ON_CALL(mock, RteSetAutoOffState(_)).WillByDefault(SaveArg<0>(&autoOffState));

        ON_CALL(mock, RteGetPowerKeyPressedEvent()).WillByDefault(Return(TRUE));
        autoOff();
        ON_CALL(mock, RteGetPowerKeyPressedEvent()).WillByDefault(Return(FALSE));
        powerStateWrites.clear();
    }

    void runCycles(int cycles)
    {
        for (int i = 0; i < cycles; i++)
        {
            autoOff();
        }
    }

    void pressPowerKeyForOneCycle()
    {
        ON_CALL(mock, RteGetPowerKeyPressedEvent()).WillByDefault(Return(TRUE));
        autoOff();
        ON_CALL(mock, RteGetPowerKeyPressedEvent()).WillByDefault(Return(FALSE));
    }
};

/**
 * @rst
 *
 * .. test:: AutoOffTest.StaysOnBeforeTimeout
 *    :id: TS_AO-001
 *    :tests: SWDD_AO-001
 *
 * @endrst
 */
TEST_F(AutoOffTest, StaysOnBeforeTimeout)
{
    // Arrange: the light is ON and nobody touches an input (SetUp)

    // Act
    runCycles(TICKS_UNTIL_OFF - 1);

    // Assert
    EXPECT_THAT(powerStateWrites, IsEmpty());
    EXPECT_EQ(FALSE, autoOffState);
}

/**
 * @rst
 *
 * .. test:: AutoOffTest.SwitchesOffAfterTimeout
 *    :id: TS_AO-002
 *    :tests: SWDD_AO-001, SWDD_AO-004
 *
 * @endrst
 */
TEST_F(AutoOffTest, SwitchesOffAfterTimeout)
{
    // Arrange: the light is ON and nobody touches an input (SetUp)

    // Act
    runCycles(TICKS_UNTIL_OFF);

    // Assert
    EXPECT_THAT(powerStateWrites, ElementsAre(POWER_STATE_OFF));
    EXPECT_EQ(TRUE, autoOffState);
}

/**
 * @rst
 *
 * .. test:: AutoOffTest.PowerKeyPressRestartsTimer
 *    :id: TS_AO-003
 *    :tests: SWDD_AO-002
 *
 * @endrst
 */
TEST_F(AutoOffTest, PowerKeyPressRestartsTimer)
{
    // Arrange
    runCycles(TICKS_UNTIL_OFF - 1);
    pressPowerKeyForOneCycle();

    // Act
    runCycles(TICKS_UNTIL_OFF - 1);

    // Assert
    EXPECT_THAT(powerStateWrites, IsEmpty());
}

/**
 * @rst
 *
 * .. test:: AutoOffTest.HeldUpKeyKeepsLightOn
 *    :id: TS_AO-004
 *    :tests: SWDD_AO-002
 *
 * @endrst
 */
TEST_F(AutoOffTest, HeldUpKeyKeepsLightOn)
{
    // Arrange
    ON_CALL(mock, RteIsKeyPressed(CONTROL_KEY_UP)).WillByDefault(Return(TRUE));

    // Act
    runCycles(2 * TICKS_UNTIL_OFF);

    // Assert
    EXPECT_THAT(powerStateWrites, IsEmpty());
}

/**
 * @rst
 *
 * .. test:: AutoOffTest.HeldDownKeyKeepsLightOn
 *    :id: TS_AO-005
 *    :tests: SWDD_AO-002
 *
 * @endrst
 */
TEST_F(AutoOffTest, HeldDownKeyKeepsLightOn)
{
    // Arrange
    ON_CALL(mock, RteIsKeyPressed(CONTROL_KEY_DOWN)).WillByDefault(Return(TRUE));

    // Act
    runCycles(2 * TICKS_UNTIL_OFF);

    // Assert
    EXPECT_THAT(powerStateWrites, IsEmpty());
}

/**
 * @rst
 *
 * .. test:: AutoOffTest.TimerRunsOnlyWhileLightIsOn
 *    :id: TS_AO-006
 *    :tests: SWDD_AO-003
 *
 * @endrst
 */
TEST_F(AutoOffTest, TimerRunsOnlyWhileLightIsOn)
{
    // Arrange: the light stays OFF for longer than the timeout, then comes ON
    ON_CALL(mock, RteGetPowerState()).WillByDefault(Return(POWER_STATE_OFF));
    runCycles(2 * TICKS_UNTIL_OFF);
    ON_CALL(mock, RteGetPowerState()).WillByDefault(Return(POWER_STATE_ON));

    // Act
    runCycles(TICKS_UNTIL_OFF - 1);

    // Assert
    EXPECT_THAT(powerStateWrites, IsEmpty());
}

/**
 * @rst
 *
 * .. test:: AutoOffTest.PowerKeyPressClearsAutoOffState
 *    :id: TS_AO-007
 *    :tests: SWDD_AO-004
 *
 * @endrst
 */
TEST_F(AutoOffTest, PowerKeyPressClearsAutoOffState)
{
    // Arrange: the timer has switched the light off
    runCycles(TICKS_UNTIL_OFF);
    ON_CALL(mock, RteGetPowerState()).WillByDefault(Return(POWER_STATE_OFF));

    // Act
    pressPowerKeyForOneCycle();

    // Assert
    EXPECT_EQ(FALSE, autoOffState);
}

/**
 * @rst
 *
 * .. test:: AutoOffTest.UpKeyPressClearsAutoOffState
 *    :id: TS_AO-008
 *    :tests: SWDD_AO-004
 *
 * @endrst
 */
TEST_F(AutoOffTest, UpKeyPressClearsAutoOffState)
{
    // Arrange: the timer has switched the light off
    runCycles(TICKS_UNTIL_OFF);
    ON_CALL(mock, RteGetPowerState()).WillByDefault(Return(POWER_STATE_OFF));
    ON_CALL(mock, RteIsKeyPressed(CONTROL_KEY_UP)).WillByDefault(Return(TRUE));

    // Act
    autoOff();

    // Assert
    EXPECT_EQ(FALSE, autoOffState);
}
