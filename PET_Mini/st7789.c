// Timing assumes TIMER1 receives an 80 MHz clock with divide-by-1:
// Pulse: approximately 12.5 us. Recovery: approximately 120 ms.

#include "st7789.h"
#include "em_gpio.h"
#include "em_timer.h"
#include "em_cmu.h"
#include "em_eusart.h"
#include "sl_sleeptimer.h"
#include <stdint.h>


enum GPIO_PINS {
    ST7789_CS_PIN       = -1,
    ST7789_DC_PIN       = 0,
    ST7789_RESET_PIN    = 1,
    ST7789_BLK_PIN      = 2,  
    ST7789_SCL_PIN      = 3,
    ST7789_SDA_PIN      = 5
};

//RST Defaults 
#define ST7789_RESET_PULSE_TOP     1000
#define ST7789_RESET_RECOVERY_TOP  10000000
#define ST7789_TIMER_START_COUNT   0

//SPI Configs
#define ST7789_SPI_BITRATE 1000000

//Init. 
TIMER_Init_TypeDef st7789_timer_config;

EUSART_SpiInit_TypeDef mySPIconfig;

EUSART_SpiAdvancedInit_TypeDef mySPI_data;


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
    mySPIconfig.clockMode = eusartClockMode3;   // SCLK idles high, sample on rising edge

    mySPI_data = (EUSART_SpiAdvancedInit_TypeDef)EUSART_SPI_ADVANCED_INIT_DEFAULT;
    mySPI_data.msbFirst = true;

    mySPIconfig.advancedSettings = &mySPI_data;

    //Init configs and eusart
    EUSART_SpiInit(EUSART1, &mySPIconfig);

    //Route GPIO to SPI 
    // Connect SPI clock to PA3.
    GPIO->EUSARTROUTE[EUSART_NUM(EUSART1)].SCLKROUTE = (gpioPortA << _GPIO_EUSART_SCLKROUTE_PORT_SHIFT)|(ST7789_SCL_PIN << _GPIO_EUSART_SCLKROUTE_PIN_SHIFT);
    GPIO->EUSARTROUTE[EUSART_NUM(EUSART1)].TXROUTE = (gpioPortA << _GPIO_EUSART_TXROUTE_PORT_SHIFT )| (ST7789_SDA_PIN << _GPIO_EUSART_TXROUTE_PIN_SHIFT);
    GPIO->EUSARTROUTE[EUSART_NUM(EUSART1)].ROUTEEN = GPIO_EUSART_ROUTEEN_TXPEN | GPIO_EUSART_ROUTEEN_SCLKPEN;

}


void st7789_transmit(uint8_t val){

    EUSART_IntClear(EUSART1, EUSART_IF_TXC);
    //Gets 8bits at once 
    EUSART_TxExt(EUSART1, val);

    //waits until transmission is complete before returning
    while(!(EUSART_IntGet(EUSART1) & EUSART_IF_TXC)){
    }
}

void st7789_write_byte(bool isData, uint8_t val){
    if(isData == false){
        //CMD
        GPIO_PinOutClear(gpioPortC, ST7789_DC_PIN);
    }
    else{
        //Data
        GPIO_PinOutSet(gpioPortC, ST7789_DC_PIN);
   }

   st7789_transmit(val);
}


uint16_t draw_rect( uint16_t x,
                    uint16_t y,
                    uint16_t x1,
                    uint16_t y1,
                    uint16_t color ){
    
    uint16_t width = x1 - x + color_offset_adj;
    uint16_t  height = y1 - y + color_offset_adj;
    uint16_t area= height * width;

    uint8_t upper_color_bit = (color >> 8) & 0xFF;
    uint8_t lower_color_bit = color & 0xFF;

   
    //sets the next 4 btyes to x:x1 bounds  
    st7789_write_byte(false, 0x2A);

    //Bit mask to get upper and lower bits for both x and x1
    st7789_write_byte(true, (x>> 8)&0xFF);
    st7789_write_byte(true, x&0xFF);
    st7789_write_byte(true, (x1>> 8)&0xFF);
    st7789_write_byte(true, x1&0xFF);

    //sets the next 4 btyes to y:y1 bounds  
    st7789_write_byte(false, 0x2B);

    //Bit mask to get upper and lower bits for both x and x1
    st7789_write_byte(true, (y>> 8)&0xFF);
    st7789_write_byte(true, y&0xFF);
    st7789_write_byte(true, (y1>> 8)&0xFF);
    st7789_write_byte(true, y1&0xFF);

    //Gets data from MCU to st7789 
    st7789_write_byte(false, 0x2C);
    
    for (int i = 0; i < area; i++ ){
        st7789_write_byte(true, upper_color_bit);
        st7789_write_byte(true, lower_color_bit);
    }
    return area;
}

void st7789_init(void){
    GPIO_SetUp();
    SPI_Setup();
    st7789_reset();

    // Leave sleep mode.
    st7789_write_byte(false, 0x11);
    sl_sleeptimer_delay_millisecond(120);

    //16 BIT SET
    st7789_write_byte(false, 0x3A);
    st7789_write_byte(true, 0x55);

    st7789_write_byte(false, 0x21);   // INVON

    //Emable Output
    st7789_write_byte(false, 0x29);
       
}