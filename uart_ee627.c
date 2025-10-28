#include "tm4c123gh6pm.h"
#include "uart_ee627.h"

// UART0 Configuration Constants
#define UART0_BASE_CLOCK   16000000U
#define UART0_BAUD_RATE    9600U

void UART_setup(){

    // Enable UART0 and GPIOA clocks
    SYSCTL_RCGCUART_R |= (1U << 0);   // enable UART0
    SYSCTL_RCGCGPIO_R |= (1U << 0);   // enable GPIOA

    // Configure PA1 as UART0 TX
    GPIO_PORTA_LOCK_R = 0x4C4F434B;      // UNLOCK COMMIT REGISTER
    GPIO_PORTA_CR_R   = 0x2;            // MAKE PORTA0 CONFIGURABLE
    GPIO_PORTA_AFSEL_R |= (1U << 1) | (1U << 0);     // Enable alt function on PA1, PA0
    GPIO_PORTA_DEN_R |= (1U << 1) | (1U << 0);       // Data Enable PA1, PA0
    GPIO_PORTA_PCTL_R &= ~((0xF << (1*4)) | (0xF << (0*4))); // clear PCTL for PA1,PA0
    GPIO_PORTA_PCTL_R |= (1U << (1*4)) | (1U << (0*4)); // set PA1,PA0 to UART (value 1)
    GPIO_PORTA_AMSEL_R &= ~((1U << 1) | (1U << 0));  // disable analog on PA1, PA0

    // Configure UART
    UART0_CTL_R &= ~0x01;   // Disable UART
    UART0_IBRD_R = 104;     // integer baud rate divisor
    UART0_FBRD_R = 11;      // fractional baud rate divisor
    UART0_LCRH_R = 0b01100000; // Set 8 bit word length, no parity.
    UART0_CC_R = 0x0; // Set System Clock

    UART0_CTL_R |= ((1U << 8) | (1U << 9) | (1U << 0)); // Enable UART and Transmission;
}


void UART_send(uint8_t data){
    while(UART0_FR_R & 0x20) continue; // Wait till the buffer is empty;
    UART0_DR_R = data;
}
