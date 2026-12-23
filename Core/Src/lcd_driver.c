#include "lcd_driver.h"
#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"

bool RED_LCD_INIT( Ctrl_Type ctrl_type ) {

    // set PA8-11 to be all no pull-up, pull-down
    GPIOA->PUPDR &= ~(0xFF << 16);

}

// bool Is_Busy() {

// }

void Send_Command( uint8_t cmd ) {

    // masks to extract the relevant bits in the command
    #define M_RS  0x80U
    #define M_RW  0x60U
    #define M_DB7 ( 0xfU << 4 )
    #define M_DB3 0xfU

    // recall zero indexing is why 6 and 16 instead of 5 and 15, respectively
    #define GPIO_OFFSET 6 // PA6-PA13
    #define RESET_OFFSET 16  
    // refer to ks0066 timing diagram for 4-bit operation
    // setup and hold times in Table 12, fig 7, 100ns should account for everything w/ 10ns buffer at worst
    
    // 
    GPIOA->BSRR |= ( FRW & FRS ) << GPIO_OFFSET << RESET_OFFSET;
    Delay_US( 1 );
    GPIOA->BSRR |= E << GPIO_OFFSET << RESET_OFFSET;
    Delay_US( 1 );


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
static void DelayUS(uint32_t us) {
    // TIM2 must be 16 MHz or this will not work
    uint32_t start = TIM2->CNT;
    uint32_t duration = us * 16;

    // note, this automatically handles overflow with wraparound!
    while (TIM2->CNT - start < duration);
}

