#include "uart_ee627.h"

int main(void)
{
    UART_setup();
    while (1)
    {
        UART_send(0xAA);
        for (volatile int i = 0; i < 100; i++); // Simple delay
    }

    return 0;
}
