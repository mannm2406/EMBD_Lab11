#include "uart_ee627.h"

int main(void)
{
    UART_setup();
    while (1)
    {
        UART_send(0x55);
        volatile int i;
        for (i = 0; i < 10000; i++); // Simple delay
    }

    return 0;
}
