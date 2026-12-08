#include "halo.h"

#define printf sim_printf
extern int sim_printf(const char* fmt, ...);

#define GPIO_DIR_REG  0x40000000
#define GPIO_IN_REG   0x40000004
#define GPIO_OUT_REG  0x40000008

#define PIN_ENABLE  0x01
#define PIN_DIR     0x02
#define PIN_STEP    0x04
#define PIN_HOME    0x08
#define PIN_END     0x10

#define MAX_STEPS 20000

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
    WRITE_REGISTER(GPIO_DIR_REG, 0x07);
    WRITE_REGISTER(GPIO_OUT_REG, PIN_ENABLE);
    delay_us(20);

    /* 1. Measure steps from startup position down to HOME */
    int steps_startup_to_home = 0;
    while (steps_startup_to_home < MAX_STEPS && step_down())
        steps_startup_to_home++;

    /* 2. Sweep from HOME up to END */
    int pulses_home_to_end = 0;
    while (pulses_home_to_end < MAX_STEPS && step_up())
        pulses_home_to_end++;

    /* 3. Return actuator back to original startup position */
    int steps_to_return = pulses_home_to_end - steps_startup_to_home;
    for (int i = 0; i < steps_to_return; i++)
        step_down();

    /* Linear axis specifications from SCARA v2 guide */
    float mm_per_step = 1.0f;
    float home_to_end_mm = 18.5f;

    float initial_height_mm = steps_startup_to_home * mm_per_step;
    float remaining_upward_mm = home_to_end_mm - initial_height_mm;

    int steps_after_down5 = steps_startup_to_home - 5;
    if (steps_after_down5 < 0) steps_after_down5 = 0;
    float height_5_down_init_mm = steps_after_down5 * mm_per_step;

    int steps_for_10mm = (int)(10.0f / mm_per_step);

    float height_5_down_end_mm = home_to_end_mm - (5.0f * mm_per_step);
    if (height_5_down_end_mm < 0.0f) height_5_down_end_mm = 0.0f;

    printf("<t:i> <m:fw> Initial height above ground: %.2f mm\n", initial_height_mm);
    printf("<t:i> <m:fw> Remaining upward travel from initial position. %.2f mm\n", remaining_upward_mm);
    printf("<t:i> <m:fw> Height after five steps down from initial position: %.2f mm\n", height_5_down_init_mm);
    printf("<t:i> <m:fw> Steps to raise the pen 10 mm from home: %d\n", steps_for_10mm);
    printf("<t:i> <m:fw> Height after five steps down from end: %.2f mm\n", height_5_down_end_mm);

    while (1)
    {
        delay_us(10);
    }
}
