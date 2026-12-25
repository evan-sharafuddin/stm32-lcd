#include "lcd_driver.h"
#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include <stdint.h>

static uint8_t row = 0;
static uint8_t col = 0;


void RED_LCD_INIT() {

    // based off of the datasheet
    #define INIT_DATA_1 0b0000101000U // function set
    #define INIT_DATA_2 0b0000001111U // display on/off control
    #define INIT_DATA_3 0b0000000001U // display clear
    #define INIT_DATA_4 0b0000000110U // entry mode set

    // actual timing requirements
    #define DELAY_1 50000U
    #define DELAY_2 50U
    #define DELAY_3 1530U

    // increase timing for debugging
    // #define DELAY   500000U
    // #define DELAY_1 500000U
    // #define DELAY_2 500000U
    // #define DELAY_3 500000U


    // wait for chip to reset
    DelayUS( DELAY_1 ); // 50ms > 30ms
    // Reset E
    GPIOA->BSRR = (1U << S_E) << GPIO_OFFSET << RESET_OFFSET;
    DelayUS( DELAY );
    // need to manually send first command since it tells ctrl that we use 4 bit mode for now on
    // Set RS, R/W
    GPIOA->BSRR = SET_BSSR( 0b00U, 0b11U );
    // Set E
    GPIOA->BSRR = 1U << S_E << GPIO_OFFSET;
    DelayUS( DELAY );
    // Set data bits (DB7:DB4)
    GPIOA->BSRR = SET_BSSR(0b0010U << S_DB, 0xFU << S_DB);
    DelayUS( DELAY );
    // Reset E
    GPIOA->BSRR = (1U << S_E) << GPIO_OFFSET << RESET_OFFSET;
    DelayUS( DELAY );

    // send other commands in four bit mode 
    Send_Command( INIT_DATA_1 );
    DelayUS( DELAY_2 ); // wait more than 39 us
    Send_Command( INIT_DATA_2 ); 
    DelayUS( DELAY_2 ); // wait more than 39 us
    Send_Command( INIT_DATA_3 );
    DelayUS( DELAY_3 );
    Send_Command( INIT_DATA_4 ); 
    DelayUS( DELAY_2 );

}


void Send_Command( uint16_t cmd ) {

    // refer to ks0066 timing diagram for 4-bit operation
    // setup and hold times in Table 12, fig 7, 100ns should account for everything w/ 10ns buffer at worst
    
    // NOTE BSRR is an atomic register, and since the set and reset are separated out you do not need to clear the bits!

    GPIOA->BSRR = SET_BSSR( (PB( cmd, M_RS, S_RS ) | PB( cmd, M_RW, S_RW )),
                            ( (1U << S_RS) | (1U << S_RW) ) );
    DelayUS( DELAY );
    
    GPIOA->BSRR = 1U << S_E << GPIO_OFFSET;
    DelayUS( DELAY );
    // Set data bits (DB7:DB4)
    GPIOA->BSRR = SET_BSSR( PB( cmd, M_DB7, S_DB ), (0xfU << S_DB));
    DelayUS( DELAY );
    // Reset E
    GPIOA->BSRR =  (1U << S_E) << GPIO_OFFSET << RESET_OFFSET;
    DelayUS( DELAY );
    // Set E 
    GPIOA->BSRR = 1U << S_E << GPIO_OFFSET;
    DelayUS( DELAY );
    // Set data bits (DB3:DB0)
    GPIOA->BSRR = SET_BSSR( PB( cmd, M_DB3, S_DB ), (0xfU << S_DB) );
    DelayUS( DELAY );
    // Reset E
    GPIOA->BSRR =  (1U << S_E) << GPIO_OFFSET << RESET_OFFSET;
    DelayUS( DELAY );

}

void Write_Char( char c ) {
    Send_Command((1U << 9) | c);

    DelayUS(39U);
    
    if ( col > 16 ) {
        row = ~row;
        col = 0;
    }
    else {
        col++;
    }
}

void Set_DDRAM_Address( uint8_t addr ) {
    // enforce maximum DDRAM address
    if ( addr > 0x67 ) {
        addr = 0x67;
    }

    Send_Command( (1U) << 7 | addr );

    DelayUS(43U);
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

