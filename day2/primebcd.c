// IOT Board Example - 7 Segment Prime Numbers Demo

#include <stdio.h>
#include "halo.h"

int fw_main(void)
{
    int num = 2;
    int i;
    int is_prime;

    // Enable 7-segment display
    WRITE_REGISTER(0x40000000, 0xFF);
    WRITE_REGISTER(0x40000008, 0x00);

    while (1)
    {
        // Assume the number is prime
        is_prime = 1;

        // Check whether the number is prime
        for (i = 2; i < num; i++)
        {
            if (num % i == 0)
            {
                is_prime = 0;
                break;
            }
        }

        // Display only prime numbers
        if (is_prime)
        {
            int digit0 = num / 10;
            int digit1 = num % 10;

            // Display the number
            WRITE_REGISTER(0x40000008, (digit1 << 4) | digit0);

            // Wait 0.5 seconds
            delay_us(500);
        }

        // Move to the next number
        num++;

        // Reset back to 2 after reaching 98
        if (num > 98)
        {
            num = 2;
        }
    }

    return 0;
}