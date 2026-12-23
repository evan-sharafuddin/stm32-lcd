#include "lcd_driver.h"
#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"

// define commands
#define CMD_CLEAR_DISPLAY           0b00'0000'0000
#define CMD_RETURN_HOME             0b00'0000'0010
#define CMD_ENTRY_RIGHT_SHIFT       0b00'0000'0111
#define CMD_ENTRY_RIGHT_NOSHIFT     0b00'0000'0110
#define CMD_DISPLAY_CURSOR_BLINK_ON 0b00'0000'1111
#define CMD_

// bool RED_LCD_INIT( Ctrl_Type ctrl_type ) {

//     // set PA8-11 to be all no pull-up, pull-down
//     GPIOA->PUPDR &= ~(0xFF << 16);

// }

// bool Is_Busy() {

// }

// TODO
// (1) initialize everything according to instructions for 4 bit initiation in instructions
// (2) Write character codes to DDRAM
// (3) Add some letters to the LCD, can do this using the CCROM (CCRAM is for programming my own letters, idrc)
//     Note that CCROM starts from 0x10
// (4) Experiment with moving the screen around
// NOTE a good starting point would be to just set the cursor to be flashing and see if it shows


void Send_Command( uint8_t cmd, uint32_t delay ) {

    // bit placement wrt registers
    // {PA12 PA11 PA10 PA9 PA8 PA7 PA6}
    // {E    DB7  DB6  DB5 DB4 RS  RW }
    //  6    5    4    3   2   1   0   (relative bit index)
        
    // bit placement in cmd
    // {RS RW DB7 DB6 DB5 DB4 DB3 DB2 DB1 BD0}
    // {9  8  7   6   5   4   3   2   1   0  } bit index

    // define masks to get bits from command
    #define M_RS  0x20U
    #define M_RW  0x10U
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

    // recall zero indexing is why 6 and 16 instead of 5 and 15, respectively
    #define GPIO_OFFSET  6U // PA6-PA12
    #define SET_OFFSET   16U  
    // refer to ks0066 timing diagram for 4-bit operation
    // setup and hold times in Table 12, fig 7, 100ns should account for everything w/ 10ns buffer at worst
    
    // NOTE BSRR is an atomic register, and since the set and reset are separated out you do not need to clear the bits!
    // 
    // Set RS, R/W
    GPIOA->BSRR |= ( PB( cmd, M_RS, S_RS ) | PB( cmd, M_RW, S_RW ) ) << GPIO_OFFSET << SET_OFFSET;
    DelayUS( delay );
    // Set E
    GPIOA->BSRR |= 1U << S_E << GPIO_OFFSET << SET_OFFSET;
    DelayUS( delay );
    // Set data bits (DB7:DB4)
    GPIOA->BSRR |= ( PB( cmd, M_DB7, S_DB )) << GPIO_OFFSET << SET_OFFSET;
    DelayUS( delay );
    // Reset E
    GPIOA->BSRR |=  ~( 1U << S_E ) << GPIO_OFFSET;
    DelayUS( delay );
    // Set E 
    GPIOA->BSRR |= 1U << S_E << GPIO_OFFSET << SET_OFFSET;
    DelayUS( delay );
    // Set data bits (DB3:DB0)
    GPIOA->BSRR |= ( PB( cmd, M_DB3, S_DB )) << GPIO_OFFSET << SET_OFFSET;
    DelayUS( delay );
    // Reset E
    GPIOA->BSRR |=  ~( 1 << S_E ) << GPIO_OFFSET;
    DelayUS( delay );

}

// all pins are set to output at first, so can just toggle bit 0
// for now, just want to set all the pins, but might want to config so I'm only doing the BF one
// PA8-11 coorespond to DB4-7
void Set_Read() {
    GPIOA->MODER &= ~(0x55U << 16); 
}


// note that reset state is push-pull so we do not ened to change OTYPER 
void Set_Write() {
    GPIOA->MODER |= (0x55U << 16); 
}

// https://community.st.com/stm32-mcus-products-25/stm32g030-microsecond-delay-125293
void DelayUS(uint32_t us) {
    // TIM2 must be 16 MHz or this will not work
    uint32_t start = TIM2->CNT;
    uint32_t duration = us * 16;

    // note, this automatically handles overflow with wraparound!
    while (TIM2->CNT - start < duration);
}

