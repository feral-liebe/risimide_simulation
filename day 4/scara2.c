#include "halo.h"

#define printf sim_printf
extern int sim_printf(const char* fmt, ...);

/* GPIO register addresses */
#define GPIO_DIR_REG  0x40000000
#define GPIO_IN_REG   0x40000004
#define GPIO_OUT_REG  0x40000008

/* GPIO pin masks */
#define PIN_ENABLE  0x01
#define PIN_DIR     0x02
#define PIN_STEP    0x04
#define PIN_HOME    0x08
#define PIN_END     0x10

#define MAX_STEPS 20000

/* Move one step UP toward END */
int step_up(void)
{
    if (READ_REGISTER(GPIO_IN_REG) & PIN_END)
        return 0;

    WRITE_REGISTER(GPIO_OUT_REG, PIN_ENABLE | PIN_DIR);
    delay_us(20);
    WRITE_REGISTER(GPIO_OUT_REG, PIN_ENABLE | PIN_DIR | PIN_STEP);
    delay_us(20);
    WRITE_REGISTER(GPIO_OUT_REG, PIN_ENABLE | PIN_DIR);
    delay_us(200);
    return 1;
}

/* Move one step DOWN toward HOME */
int step_down(void)
{
    if (READ_REGISTER(GPIO_IN_REG) & PIN_HOME)
        return 0;

    WRITE_REGISTER(GPIO_OUT_REG, PIN_ENABLE);
    delay_us(20);
    WRITE_REGISTER(GPIO_OUT_REG, PIN_ENABLE | PIN_STEP);
    delay_us(20);
    WRITE_REGISTER(GPIO_OUT_REG, PIN_ENABLE);
    delay_us(200);
    return 1;
}

void fw_main(void)
{
    /* Configure GPIO 0-2 as outputs and GPIO 3-4 as inputs */
    WRITE_REGISTER(GPIO_DIR_REG, 0x07);
    WRITE_REGISTER(GPIO_OUT_REG, PIN_ENABLE);
    delay_us(20);

    /* 1. Move pen to HOME limit first */
    int safety_count = 0;
    while (safety_count < MAX_STEPS && step_down())
    {
        safety_count++;
    }

    /* 2. Count step pulses required to move from HOME to END limit */
    int home_to_end_pulses = 0;
    while (home_to_end_pulses < MAX_STEPS && step_up())
    {
        home_to_end_pulses++;
    }

    /* Print result with required simulator tags */
    printf("<t:i> <m:fw> Step pulses from home to end limit: %d\n", home_to_end_pulses);

    /* Keep firmware running and allow simulation time to advance */
    while (1)
    {
        delay_us(10);
    }
}
