#include "halo.h"
#include <stdio.h>
#include <math.h>

#define PI 3.141592653589793
#define RAD_TO_DEG(rad) ((rad) * 180.0 / PI)

#define L1 10.0
#define L2 10.0

/* Convert servo angle to PWM duty cycle */
unsigned int angle_to_duty_us(unsigned int angle)
{
    if (angle > 180) angle = 180;
    return 40000 + (angle * 40000) / 180;
}

/* Inverse kinematics */
void inverse_kinematics(float x, float y, float* t1, float* t2)
{
    float d = (x*x + y*y - L1*L1 - L2*L2) / (2*L1*L2);

    if (d >  1.0) d =  1.0;
    if (d < -1.0) d = -1.0;

    float theta2 = acos(d);
    float theta1 = atan2(y, x) -
                   atan2(L2 * sin(theta2), L1 + L2 * cos(theta2));

    *t1 = RAD_TO_DEG(theta1);
    *t2 = RAD_TO_DEG(theta2);
}

/* Move end-effector */
void move_to(float x, float y)
{
    float t1, t2;
    inverse_kinematics(x, y, &t1, &t2);

    if (t1 < 0)   t1 = 0;
    if (t1 > 180) t1 = 180;
    if (t2 < 0)   t2 = 0;
    if (t2 > 180) t2 = 180;

    WRITE_REGISTER(0x40004004, angle_to_duty_us((unsigned int)t1));
    WRITE_REGISTER(0x40004044, angle_to_duty_us((unsigned int)t2));

    delay_us(200);
}

/* PWM init */
void initialize_pwm(void)
{
    WRITE_REGISTER(0x40004000, 800000);
    WRITE_REGISTER(0x40004040, 800000);
    WRITE_REGISTER(0x40004008, 0x01);
    WRITE_REGISTER(0x40004048, 0x01);
}

/* Linear interpolation */
void move_line(float xs, float ys, float xe, float ye, int steps)
{
    for (int i = 0; i <= steps; i++)
    {
        float x = xs + i * (xe - xs) / steps;
        float y = ys + i * (ye - ys) / steps;
        move_to(x, y);
    }
}

/* Draw 5-pointed star */
void draw_star(void)
{
    int steps = 25;

    float cx = -7.5;   // Center X (same region as previous rectangle)
    float cy = 12.5;   // Center Y
    float r  = 3.0;    // Outer radius of the star

    float vx[5], vy[5];

    // Calculate the 5 outer vertices starting from the top point (90 deg)
    for (int i = 0; i < 5; i++)
    {
        float angle = (PI / 2.0) + i * (2.0 * PI / 5.0);
        vx[i] = cx + r * cos(angle);
        vy[i] = cy + r * sin(angle);
    }

    // Connect every 2nd vertex to trace a continuous star: 0 -> 2 -> 4 -> 1 -> 3 -> 0
    move_line(vx[0], vy[0], vx[2], vy[2], steps);
    move_line(vx[2], vy[2], vx[4], vy[4], steps);
    move_line(vx[4], vy[4], vx[1], vy[1], steps);
    move_line(vx[1], vy[1], vx[3], vy[3], steps);
    move_line(vx[3], vy[3], vx[0], vy[0], steps);
}

/* Main */
void fw_main(void)
{
    initialize_pwm();

    while (1)
    {
        draw_star();
    }
}
