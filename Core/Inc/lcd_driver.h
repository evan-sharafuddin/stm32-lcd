/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#include "stm32f4xx.h"
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"
#include "stm32f4xx_nucleo.h"

// define KS0066U Instructions
#define K_CLEAR_DISPLAY 0x1U

typedef enum {
    8BIT_CTRL,
    4BIT_CTRL
} Ctrl_Type;


void RED_LCD_INIT( Ctrl_Type );

bool Is_Busy();

void Set_Read();
void Set_Write();

void Send_Command( uint8_t, uint32_t );

static void DelayUS(uint32_t );

