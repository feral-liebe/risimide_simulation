#include "halo.h"
#include <math.h>

#define printf sim_printf
extern int sim_printf(const char* fmt, ...);

#define PI 3.141592653589793
#define RAD_TO_DEG(rad) ((rad) * 180.0 / PI)

#define L1 10.0
#define L2 10.0

/* Convert angle to PWM duty cycle */
unsigned int angle_to_duty_us(unsigned int angle)
{
    if (angle > 180) angle = 180;
    return 40000 + (angle * 40000) / 180;
}

/* PWM Initialization */
void initialize_pwm(void)
{
    WRITE_REGISTER(0x40004000, 800000);
    WRITE_REGISTER(0x40004040, 800000);
    WRITE_REGISTER(0x40004008, 0x01);
    WRITE_REGISTER(0x40004048, 0x01);
}

/* Inverse Kinematics */
void inverse_kinematics(float x, float y,
                        float* t1, float* t2)
{
    float d = (x * x + y * y - L1 * L1 - L2 * L2)
              / (2 * L1 * L2);

    if (d > 1.0) d = 1.0;
    if (d < -1.0) d = -1.0;

    float theta2 = acos(d);

    float theta1 = atan2(y, x)
                   - atan2(L2 * sin(theta2),
                           L1 + L2 * cos(theta2));

    *t1 = RAD_TO_DEG(theta1);
    *t2 = RAD_TO_DEG(theta2);
}

/* Move End Effector */
void move_to(float x, float y)
{
    float t1, t2;

    inverse_kinematics(x, y, &t1, &t2);

    if (t1 < 0) t1 = 0;
    if (t1 > 180) t1 = 180;

    if (t2 < 0) t2 = 0;
    if (t2 > 180) t2 = 180;

    WRITE_REGISTER(
        0x40004004,
        angle_to_duty_us((unsigned int)t1)
    );

    WRITE_REGISTER(
        0x40004044,
        angle_to_duty_us((unsigned int)t2)
    );

    delay_us(200);
}

/* Draw Square */
void draw_square(float cx, float cy,
                 float side, int points)
{
    float half = side / 2.0;

    float x1 = cx - half;
    float y1 = cy - half;

    float x2 = cx + half;
    float y2 = cy - half;

    float x3 = cx + half;
    float y3 = cy + half;

    float x4 = cx - half;
    float y4 = cy + half;

    /* First side */
    for (int i = 0; i <= points; i++)
    {
        float t = (float)i / points;
        move_to(x1 + t * (x2 - x1),
                y1 + t * (y2 - y1));
    }

    /* Second side */
    for (int i = 0; i <= points; i++)
    {
        float t = (float)i / points;
        move_to(x2 + t * (x3 - x2),
                y2 + t * (y3 - y2));
    }

    /* Third side */
    for (int i = 0; i <= points; i++)
    {
        float t = (float)i / points;
        move_to(x3 + t * (x4 - x3),
                y3 + t * (y4 - y3));
    }

    /* Fourth side */
    for (int i = 0; i <= points; i++)
    {
        float t = (float)i / points;
        move_to(x4 + t * (x1 - x4),
                y4 + t * (y1 - y4));
    }
}

/* Main Program */
void fw_main(void)
{
    initialize_pwm();

    /* Stepper Motor Initialization */
    /* Bit 0 = ENABLE, Bit 1 = DIR, Bit 2 = STEP */
    /* Bit 3 = HOME, Bit 4 = END */

    WRITE_REGISTER(0x40000000, 0x07);

    unsigned int gpio_out = 0x3;
    WRITE_REGISTER(0x40000008, gpio_out);

    unsigned int reg_value = 0;

    /* Stepper Motor Movement */
    for (int i = 0; i < 1000; i++)
    {
        WRITE_REGISTER(0x40000008, gpio_out | 0x4);
        delay_us(20);

        WRITE_REGISTER(0x40000008, gpio_out);
        delay_us(200);

        reg_value = READ_REGISTER(0x40000004);

        printf("register value:0x%x\n", reg_value);

        if (reg_value & 0x10)
        {
            gpio_out &= ~0x2;
            WRITE_REGISTER(0x40000008, gpio_out);
        }
        else if (reg_value & 0x08)
        {
            gpio_out |= 0x2;
            WRITE_REGISTER(0x40000008, gpio_out);
            break;
        }
    }

    printf("Executing SCARA Square Trajectory Test\n");

    /* Continuous Square Trajectory */
    while (1)
    {
        draw_square(5.5, 12.5, 6.0, 20);
    }
}