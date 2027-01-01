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
    st7789_init();

    //------------Testing Red------------ 
    draw_rect(0, 0, 120, 120, ST7789_BLack);
    draw_rect( 120, 0, 240, 120, ST7789_WHITE);
    draw_rect(0, 120, 120, 240, ST7789_WHITE);
    draw_rect( 120, 120, 240, 240, ST7789_BLack);

    



}

/***************************************************************************
 App ticking function.
 ******************************************************************************/
void app_process_action(void)
{
    
} 
