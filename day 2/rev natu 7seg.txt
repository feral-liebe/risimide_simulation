#include <stdio.h>
#include "halo.h"

int fw_main(void) {
    int num = 99; // Start at 99

    // Enable 7-segment display
    WRITE_REGISTER(0x40000000, 0xFF);
    WRITE_REGISTER(0x40000008, 0x00);

    while (1) {
        int digit0 = num / 10;
        int digit1 = num % 10;

        // Display the number
        WRITE_REGISTER(0x40000008, (digit1 << 4) | digit0);

        // Delay between updates
        delay_us(250);

        // Move to the previous number
        num -= 1;

        // Reset back to 99 after reaching 0
        if (num < 0) {
            num = 99;
        }
    }

    return 0;
}