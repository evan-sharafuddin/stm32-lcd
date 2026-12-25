/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __LCD_DRIVER_H
#define __LCD_DRIVER_H


#include "stm32f4xx.h"
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"
#include "stm32f4xx_nucleo.h"

#define LINE1 0x0U
#define LINE2 0x28U
#define N_COL 16U
#define DELAY 1U // this is used inside 

// recall zero indexing is why 6 and 16 instead of 5 and 15, respectively
#define GPIO_OFFSET  6U // PA6-PA12
#define RESET_OFFSET   16U 

// bit placement wrt registers
// {PA12 PA11 PA10 PA9 PA8 PA7 PA6}
// {E    DB7  DB6  DB5 DB4 RS  RW }
//  6    5    4    3   2   1   0   (relative bit index)
    
// bit placement in cmd
// {RS RW DB7 DB6 DB5 DB4 DB3 DB2 DB1 BD0}
// {9  8  7   6   5   4   3   2   1   0  } bit index

// define masks to get bits from command
#define M_RS  (0x1U << 9)
#define M_RW  (0x1U << 8)
#define M_DB7 ( 0xfU << 4 )
#define M_DB3 0xfU

// define bitshifts to move bits to right relative position
#define S_RW  0U
#define S_RS  1U
#define S_DB  2U
#define S_E   6U

// define macro to implement the correct bit placement
// basically, this gets you the bit in the correct relative position for adjusting the registers
// add parentehsis around individual arguments because they can be smth like (a | 0x23) and operator precedence matters then
// a & -a gets you the lowest set bit, also note that -a = ~a + 1 for an unsigned int
// divide instead of shift the mask&-mask part because this gets you 2^k, where k is rightmost set bit
//     and we want to shift by this k, which is what the division will do
#define PB(val, mask, shift) ( (((uint32_t)(val)) & (mask)) / ((mask) & -(mask)) << (shift) )

// define a macro that sets the appropriate pins while resetting the other values to ensure they dont stay as set
// note that setting a zero to a pin does absolutely nothing with BSRR register
// use this for all signals except for E, which we explicitly set and reset
#define SET_BSSR( data, reg_mask ) ( (data) << GPIO_OFFSET \
                                       | ( ~(data) & (reg_mask) ) << GPIO_OFFSET << RESET_OFFSET )
                                       


void RED_LCD_INIT();

// bool Is_Busy();

void Set_Read();
void Set_Write();

void Send_Command( uint16_t );

void Write_Char( char );
// void Write_Line_1( )

void Set_DDRAM_Address( uint8_t );


void DelayUS(uint32_t );

#ifdef __cplusplus
}
#endif

#endif