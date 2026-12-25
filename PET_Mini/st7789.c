#include "st7789.h"
#include "em_gpio.h"
#include "em_timer.h"
#include "em_cmu.h"
#include <stdbool.h>

#define ST7789_RESET_PORT          gpioPortC
#define ST7789_RESET_PIN           1
#define ST7789_RESET_PULSE_TOP     1000
#define ST7789_RESET_RECOVERY_TOP  9600000
#define ST7789_TIMER_START_COUNT   0

// Timing assumes TIMER1 receives an 80 MHz clock with divide-by-1:
// Pulse: approximately 12.5 us. Recovery: approximately 120 ms.
TIMER_Init_TypeDef st7789_timer_config;

// Perform a hardware reset, then wait for display recovery.
// Blocks the calling code during both waits.
// Assumes the GPIO clock is enabled and TIMER1 is available.
void st7789_reset(void)
{
    // Supply TIMER1's peripheral clock without starting its counter.
    CMU_ClockEnable(cmuClock_TIMER1, true);
    CMU_ClockEnable(cmuClock_GPIO, true);

    // Load defaults, then configure a single counting cycle.
    st7789_timer_config = (TIMER_Init_TypeDef)TIMER_INIT_DEFAULT;
    st7789_timer_config.oneShot = true;

    // Keep counting disabled until reset has been asserted.
    st7789_timer_config.enable = false;
    TIMER_Init(TIMER1, &st7789_timer_config);

    // Configure the reset pin as an output and assert reset LOW.
    GPIO_PinModeSet(ST7789_RESET_PORT,
                    ST7789_RESET_PIN,
                    gpioModePushPull,
                    0);

    // Clear any old overflow and configure the reset pulse duration.
    // RES must remain LOW for at least 10 us.
    TIMER_IntClear(TIMER1, TIMER_IF_OF);
    TIMER_TopSet(TIMER1, ST7789_RESET_PULSE_TOP);
    TIMER_Enable(TIMER1, true);

    // Wait for the one-shot counting cycle to finish.
    while (!(TIMER_IntGet(TIMER1) & TIMER_IF_OF)) {
    }

    TIMER_Enable(TIMER1, false);

    // Release reset HIGH. Display recovery begins at this edge.
    GPIO_PinModeSet(ST7789_RESET_PORT,
                    ST7789_RESET_PIN,
                    gpioModePushPull,
                    1);

    // Discard the first overflow before reusing the stopped timer.
    TIMER_IntClear(TIMER1, TIMER_IF_OF);

    // Start the recovery interval from a known counter value.
    TIMER_CounterSet(TIMER1, ST7789_TIMER_START_COUNT);
    TIMER_TopSet(TIMER1, ST7789_RESET_RECOVERY_TOP);
    TIMER_Enable(TIMER1, true);

    // Allow recovery before returning to the caller.
    while (!(TIMER_IntGet(TIMER1) & TIMER_IF_OF)) {
    }

}