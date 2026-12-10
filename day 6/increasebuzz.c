#include "halo.h"

#define GPIO_DIR 0x40000000
#define GPIO_IN 0x40000004
#define GPIO_OUT 0x40000008
#define PWM_PERIOD 0x40004000
#define PWM_DUTY 0x40004004
#define PWM_CONTROL 0x40004008

void fw_main(void)
{
    int i = 0, ones = 0, tens = 0, d = 0, step = 0;
    int duty_percent = 50;
    int low_freq = 500;
    int high_freq = 2000;
    int frequency_hz = low_freq;
    WRITE_REGISTER(GPIO_DIR, 0xFF);

    while (i < 100)
    {
        ones = i % 10;
        tens = i / 10;
        step = (high_freq - low_freq) / 100;
        frequency_hz = frequency_hz + step;
        int period_counts = 40000000 / frequency_hz;
        int duty_counts = period_counts * duty_percent / 100;

        WRITE_REGISTER(PWM_PERIOD, period_counts);

        WRITE_REGISTER(GPIO_OUT, (ones << 4) | tens);
        WRITE_REGISTER(PWM_DUTY, duty_counts);
        delay_us(100);
        WRITE_REGISTER(PWM_DUTY, 0);
        delay_us(100);
        i++;
    }

    while (1)
    {
        delay_us(10);
    }
}
