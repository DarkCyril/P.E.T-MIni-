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
#include "st7789.h"


void app_init(void)
{   
    //Inital GPIO states
    GPIO_SetUp();

    //Expected RST from datasheet 
    st7789_reset();   

    SPI_Setup();

    //Inital Write Byte 
    st7789_write_byte(true, 0xAB);
    st7789_write_byte(false, 0x91);
    st7789_write_byte(true, 0x33);
    st7789_write_byte(false, 0x11);

   




}

/***************************************************************************
 App ticking function.
 ******************************************************************************/
void app_process_action(void)
{
    
} 
