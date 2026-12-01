#include "halo.h"
#include <math.h>
#include <stdio.h>

#define printf sim_printf

extern int sim_printf(const char* fmt, ...);

#define PI 3.141592653589793
#define RAD_TO_DEG(rad) ((rad) * 180.0 / PI)

#define L1 10.0
#define L2 10.0

/* Function declarations */
unsigned int angle_to_duty_us(unsigned int angle);
void initialize_pwm(void);

void inverse_kinematics(float x, float y,
                        float* t1, float* t2);

void move_to(float x, float y);

void draw_rectangle(float x, float y,
                    float width, float height,
                    int points);


/* Convert angle to PWM duty cycle */
unsigned int angle_to_duty_us(unsigned int angle)
{
    if (angle > 180)
        angle = 180;

    return 40000 + (angle * 40000) / 180;
}


/* PWM Initialization */
void initialize_pwm(void)
{
    WRITE_REGISTER(0x40004000, 800000);
    WRITE_REGISTER(0x40004040, 800000);

    WRITE_REGISTER(0x40004008, 0x01);
    WRITE_REGISTER(0x40004048, 0x01);

    printf("SCARA PWM Initialized\n");
}


/* Inverse Kinematics */
void inverse_kinematics(float x, float y,
                        float* t1, float* t2)
{
    float d;

    d = (x*x + y*y - L1*L1 - L2*L2)
        / (2 * L1 * L2);

    /* Check workspace */
    if (d > 1.0)
        d = 1.0;

    if (d < -1.0)
        d = -1.0;

    float theta2 = acos(d);

    float theta1 =
        atan2(y, x) -
        atan2(L2 * sin(theta2),
              L1 + L2 * cos(theta2));

    *t1 = RAD_TO_DEG(theta1);
    *t2 = RAD_TO_DEG(theta2);
}


/* Move End Effector */
void move_to(float x, float y)
{
    float t1, t2;

    inverse_kinematics(x, y, &t1, &t2);

    /* Servo angle limits */
    if (t1 < 0)
        t1 = 0;

    if (t1 > 180)
        t1 = 180;

    if (t2 < 0)
        t2 = 0;

    if (t2 > 180)
        t2 = 180;

    /* Write PWM values */
    WRITE_REGISTER(0x40004004,
                   angle_to_duty_us((unsigned int)t1));

    WRITE_REGISTER(0x40004044,
                   angle_to_duty_us((unsigned int)t2));

    delay_us(200);
}


/* Draw Rectangle */
void draw_rectangle(float x, float y,
                    float width, float height,
                    int points)
{
    float x1 = x;
    float y1 = y;

    float x2 = x + width;
    float y2 = y;

    float x3 = x + width;
    float y3 = y + height;

    float x4 = x;
    float y4 = y + height;

    int p = points / 4;

    if (p < 1)
        p = 1;

    float t;

    /* Side 1: P1 to P2 */
    for (int i = 0; i <= p; i++)
    {
        t = (float)i / p;

        move_to(x1 + t * (x2 - x1),
                y1 + t * (y2 - y1));
    }

    /* Side 2: P2 to P3 */
    for (int i = 0; i <= p; i++)
    {
        t = (float)i / p;

        move_to(x2 + t * (x3 - x2),
                y2 + t * (y3 - y2));
    }

    /* Side 3: P3 to P4 */
    for (int i = 0; i <= p; i++)
    {
        t = (float)i / p;

        move_to(x3 + t * (x4 - x3),
                y3 + t * (y4 - y3));
    }

    /* Side 4: P4 to P1 */
    for (int i = 0; i <= p; i++)
    {
        t = (float)i / p;

        move_to(x4 + t * (x1 - x4),
                y4 + t * (y1 - y4));
    }
}


/* Main Firmware */
void fw_main(void)
{
    initialize_pwm();

    /* Stepper motor GPIO configuration */

    /*
       bit0 = ENABLE
       bit1 = DIR
       bit2 = STEP

       GPIO input:
       bit3 = HOME
       bit4 = END
    */

    WRITE_REGISTER(0x40000000, 0x07);

    unsigned int gpio_out = 0x3;
    unsigned int reg_value = 0;

    printf("Stepper Motor Initialization\n");

    /* Stepper motor movement */
    for (int i = 0; i < 1000; i++)
    {
        /* Generate STEP pulse */
        WRITE_REGISTER(0x40000008,
                       gpio_out | 0x4);

        delay_us(20);

        WRITE_REGISTER(0x40000008,
                       gpio_out);

        delay_us(200);

        reg_value = READ_REGISTER(0x40000004);

        printf("GPIO Input: 0x%x\n", reg_value);

        /* END switch reached */
        if (reg_value & 0x10)
        {
            gpio_out &= ~0x2;

            WRITE_REGISTER(0x40000008,
                           gpio_out);
        }

        /* HOME switch reached */
        else if (reg_value & 0x08)
        {
            gpio_out |= 0x2;

            WRITE_REGISTER(0x40000008,
                           gpio_out);

            break;
        }
    }

    printf("Executing SCARA Rectangle Test\n");

    /* Rectangle trajectory */
    while (1)
    {
        /*
           Rectangle starting point = (2,7)
           Width = 4 units
           Height = 5 units
           Total trajectory points = 100
        */

        draw_rectangle(2.0, 7.0, 4.0, 5.0, 100);
    }
}