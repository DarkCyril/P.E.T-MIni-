/***************************************************************************//**
 * @file
 * @brief Top level application functions
 *******************************************************************************
 * # License
 * <b>Copyright 2020 Silicon Laboratories Inc. www.silabs.com</b>
 *******************************************************************************
 *
 * The licensor of this software is Silicon Laboratories Inc. Your use of this
 * software is governed by the terms of Silicon Labs Master Software License
 * Agreement (MSLA) available at
 * www.silabs.com/about-us/legal/master-software-license-agreement. This
 * software is distributed to you in Source Code format and is governed by the
 * sections of the MSLA applicable to Source Code.
 *
 ******************************************************************************/

/***************************************************************************//**
 * Initialize application.
 ******************************************************************************/
#include <stdint.h>
//#include "em_device.h"
#include "em_cmu.h"
#include "em_gpio.h"
#include "em_timer.h" 


// Define GPIO base address for the specific microcontroller
volatile uint32_t *reg =  (volatile uint32_t*) GPIO_BASE;

// Define the offset for the DOUT register 
#define PORTC_DOUT_OFFSET 0x0A0

// Define a mask for the GPIO pin (for example, pin 0)
uint32_t mask;

// Define a pointer to the DOUT register for Port C
volatile uint32_t *PORTC_DOUT = (volatile uint32_t *) (GPIO_BASE + PORTC_DOUT_OFFSET);

//State definitions for GPIO pin
#define HIGH 1
#define LOW 0

typedef enum{
    GPIO_PIN_0,
    GPIO_PIN_1,
    GPIO_PIN_2,
    GPIO_PIN_3,
    GPIO_PIN_4,
    GPIO_PIN_5,
    GPIO_PIN_6,
    GPIO_PIN_7,
    GPIO_PIN_8,
    GPIO_PIN_9,
    GPIO_PIN_10,
}GPIO_PINS;

typedef enum{
    GPIO_PORT_A,
    GPIO_PORT_B,
    GPIO_PORT_C,
}GPIO_PORTS;

// Structure to hold GPIO port and pin information
typedef struct{
    GPIO_PORTS port;
    GPIO_PINS pin;
}ID_GPIO;

TIMER_Init_TypeDef myconfigs = TIMER_INIT_DEFAULT;



uint32_t viewer_freq;

void app_init(void)
{
    // Enable clock for modules
    CMU_ClockEnable(cmuClock_GPIO, true);   
    CMU_ClockEnable(cmuClock_TIMER0, true); // Enable clock for TIMER0

    
    // Set the top value for TIMER0 to 50000
    TIMER_TopSet(TIMER0, 2499999);
    
    // Set the prescaler for TIMER0 to divide by 16
    myconfigs.prescale = timerPrescale16;

    //Initialize TIMER0 with default configurations
    TIMER_Init(TIMER0, &myconfigs);

    // Enable TIMER0
    TIMER_Enable(TIMER0, true);


    // Configure GPIO pin as push-pull output and set it to LOW
    GPIO_PinModeSet(GPIO_PORT_C, GPIO_PIN_0, gpioModePushPull, LOW);

    // Initialize GPIO pin (for example, Port C, Pin 0)
    ID_GPIO ID_GPIO = {GPIO_PORT_C, GPIO_PIN_0};
    mask = 1 << ID_GPIO.pin;

}

/***************************************************************************
 App ticking function.
 ******************************************************************************/
void app_process_action(void)
{
    // Get the frequency of TIMER0 clock. Currently at 80MHz (Debugging)
    viewer_freq = CMU_ClockFreqGet(cmuClock_TIMER0);

    if(TIMER_IntGet(TIMER0) & TIMER_IF_OF){
    //Flashing Led on and off 
    *PORTC_DOUT ^= mask;

    //X Clear the overflow interrupt flag for TIMER0
    TIMER_IntClear(TIMER0, TIMER_IF_OF);

    }

    
}
