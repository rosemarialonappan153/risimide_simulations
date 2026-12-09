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
    if (steps <= 0) return;

    for (int i = 0; i <= steps; i++)
    {
        float x = xs + i * (xe - xs) / steps;
        float y = ys + i * (ye - ys) / steps;
        move_to(x, y);
    }
}

/* Draw regular octagon centered at (cx, cy) with circumradius r */
void draw_octagon(float cx, float cy, float r, int steps_per_side)
{
    if (steps_per_side <= 0) return;

    const int sides = 8;
    float start_angle = (float)PI / 8.0f;  // flat top and bottom edges (22.5 deg offset)

    float prev_x = cx + r * cosf(start_angle);
    float prev_y = cy + r * sinf(start_angle);

    for (int i = 1; i <= sides; i++)
    {
        float angle = start_angle + (2.0f * (float)PI * i) / sides;
        float next_x = cx + r * cosf(angle);
        float next_y = cy + r * sinf(angle);

        move_line(prev_x, prev_y, next_x, next_y, steps_per_side);

        prev_x = next_x;
        prev_y = next_y;
    }
}

/* Main */
void fw_main(void)
{
    initialize_pwm();

    while (1)
    {
        // Centered at (-10.0, 12.0) with radius 4.0 and 15 interpolation steps per edge
        draw_octagon(-10.0f, 12.0f, 4.0f, 15);
    }
}

