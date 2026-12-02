// IOT Board Example - 7 Segment Prime Number Demo
#include <stdio.h>
#include "halo.h"

int is_prime(int n)
{
    if (n < 2)
        return 0;

    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
            return 0;
    }

    return 1;
}

int fw_main(void)
{
    int num;

    // Enable 7-segment display
    WRITE_REGISTER(0x40000000, 0xFF);
    WRITE_REGISTER(0x40000008, 0x00);

    // Ascending: Prime numbers from 0 to 99
    for (num = 0; num <= 99; num++)
    {
        if (is_prime(num))
        {
            int digit0 = num / 10;
            int digit1 = num % 10;

            WRITE_REGISTER(0x40000008,
                           (digit1 << 4) | digit0);

            delay_us(500);
        }
    }

    // Descending: Prime numbers from 99 to 0
    for (num = 99; num >= 0; num--)
    {
        if (is_prime(num))
        {
            int digit0 = num / 10;
            int digit1 = num % 10;

            WRITE_REGISTER(0x40000008,
                           (digit1 << 4) | digit0);

            delay_us(500);
        }
    }

    while (1)
    {
        // Keep program running
    }

    return 0;
}