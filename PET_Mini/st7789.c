#include "st7789.h"
#include "em_gpio.h"
#include "em_timer.h"
#include "em_cmu.h"
#include "em_eusart.h"
#include <stdbool.h>


enum GPIO_PINS {
    ST7789_CS_PIN       = -1,
    ST7789_DC_PIN       = 0,
    ST7789_RESET_PIN    = 1,
    ST7789_BLK_PIN      = 2,  
    ST7789_SCL_PIN      = 3,
    ST7789_SDA_PIN      = 5
};

//RST Configs 
#define ST7789_RESET_PULSE_TOP     1000
#define ST7789_RESET_RECOVERY_TOP  10000000
#define ST7789_TIMER_START_COUNT   0

//SPI Configs
#define ST7789_SPI_BITRATE 1000000

// Timing assumes TIMER1 receives an 80 MHz clock with divide-by-1:
// Pulse: approximately 12.5 us. Recovery: approximately 120 ms.
TIMER_Init_TypeDef st7789_timer_config;


EUSART_SpiInit_TypeDef mySPIconfig;


// Perform a hardware reset, then wait for display recovery.
// Blocks the calling code during both waits.
// Assumes the GPIO clock is enabled and TIMER1 is available.
void st7789_reset(void)
{
    // Supply TIMER1's peripheral clock without starting its counter.
    CMU_ClockEnable(cmuClock_TIMER1, true);

    // Load defaults, then configure a single counting cycle.
    st7789_timer_config = (TIMER_Init_TypeDef)TIMER_INIT_DEFAULT;
    st7789_timer_config.oneShot = true;

    // Keep counting disabled until reset has been asserted.
    st7789_timer_config.enable = false;
    TIMER_Init(TIMER1, &st7789_timer_config);

    // Configure the reset pin as an output and assert reset LOW.
    GPIO_PinOutClear(gpioPortC, ST7789_RESET_PIN );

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
    GPIO_PinOutSet(gpioPortC, ST7789_RESET_PIN);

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

void GPIO_SetUp(void){
    //Initalize the GPIO CLK
    CMU_ClockEnable(cmuClock_GPIO, true);

    //Inital State of RST [High]
    GPIO_PinModeSet(gpioPortC,
                    ST7789_RESET_PIN,
                    gpioModePushPull,
                    1);

    //DC --> Cmd Mode at Launch 
    GPIO_PinModeSet(gpioPortC,
                    ST7789_DC_PIN,
                    gpioModePushPull,
                    0);

    //Black Light --> 1 [ON]: LATER PWM WILL BE USED
    GPIO_PinModeSet(gpioPortC,
                    ST7789_BLK_PIN,
                    gpioModePushPull,
                    1);
    
    //SCL --> LOW (Init.)
    GPIO_PinModeSet(gpioPortA,
                    ST7789_SCL_PIN,
                    gpioModePushPull,
                    0);

    //SDA -->  LOW (Init.)
    GPIO_PinModeSet(gpioPortA,
                    ST7789_SDA_PIN,
                    gpioModePushPull,
                    0);
}

void SPI_Setup(void){
    //Initalize the SPI CLK
    CMU_ClockEnable(cmuClock_EUSART1, true);

    //SPI CONFIGS
    mySPIconfig = (EUSART_SpiInit_TypeDef)EUSART_SPI_MASTER_INIT_DEFAULT_HF; 
    mySPIconfig.bitRate = ST7789_SPI_BITRATE;

    //Init configs and eusart
    EUSART_SpiInit(EUSART1, &mySPIconfig);

    //Route GPIO to SPI 
    // Connect SPI clock to PA3.
    GPIO->EUSARTROUTE[EUSART_NUM(EUSART1)].SCLKROUTE = (gpioPortA << _GPIO_EUSART_SCLKROUTE_PORT_SHIFT)|(ST7789_SCL_PIN << _GPIO_EUSART_SCLKROUTE_PIN_SHIFT);
    GPIO->EUSARTROUTE[EUSART_NUM(EUSART1)].TXROUTE = (gpioPortA << _GPIO_EUSART_TXROUTE_PORT_SHIFT )| (ST7789_SDA_PIN << _GPIO_EUSART_TXROUTE_PIN_SHIFT);
    GPIO->EUSARTROUTE[EUSART_NUM(EUSART1)].ROUTEEN = GPIO_EUSART_ROUTEEN_TXPEN | GPIO_EUSART_ROUTEEN_SCLKPEN;

}


void SPI_Write(void){
    //Debug Value 
    uint8_t test_val = 0x2A;
    EUSART_TxExt(EUSART1, test_val);
}