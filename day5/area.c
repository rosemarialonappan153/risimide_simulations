#include "halo.h"

#define printf sim_printf
extern int sim_printf(const char* fmt, ...);

/* GPIO0 registers */
#define GPIO0_DIR 0x40000000
#define GPIO0_IN 0x40000004
#define GPIO0_OUT 0x40000008

/* GPIO1 registers */
#define GPIO1_DIR 0x40000400
#define GPIO1_IN 0x40000404
#define GPIO1_OUT 0x40000408

/* X-axis pins: GPIO0 */
#define X_ENABLE (1 << 0)
#define X_DIR (1 << 1)
#define X_STEP (1 << 2)
#define X_HOME (1 << 3)
#define X_END (1 << 4)

/* Z-axis pins: GPIO1 */
#define Z_ENABLE (1 << 2)
#define Z_DIR (1 << 3)
#define Z_STEP (1 << 4)
#define Z_HOME (1 << 5)
#define Z_END (1 << 6)

/* Safety limit */
#define MAX_STEPS 20000

void delay(void)
{
    volatile int i;
    for (i = 0; i < 100; i++);
}

/* Move X axis one step */
void step_x(int direction)
{
    WRITE_REGISTER(GPIO0_OUT, X_ENABLE | direction);
    delay();

    WRITE_REGISTER(GPIO0_OUT, X_ENABLE | direction | X_STEP);
    delay();

    WRITE_REGISTER(GPIO0_OUT, X_ENABLE | direction);
    delay();
}

/* Move Z axis one step */
void step_z(int direction)
{
    WRITE_REGISTER(GPIO1_OUT, Z_ENABLE | direction);
    delay();

    WRITE_REGISTER(GPIO1_OUT, Z_ENABLE | direction | Z_STEP);
    delay();

    WRITE_REGISTER(GPIO1_OUT, Z_ENABLE | direction);
    delay();
}

/* X axis: HOME to END */
void x_home_to_end(void)
{
    int count = 0;

    printf("X: HOME to END\n");

    while (!(READ_REGISTER(GPIO0_IN) & X_END))
    {
        if (count >= MAX_STEPS)
        {
            printf("X END not detected. Stopping.\n");
            break;
        }

        step_x(X_DIR);
        count++;
    }

    printf("X forward steps = %d\n", count);
}

/* X axis: END to HOME */
void x_end_to_home(void)
{
    int count = 0;

    printf("X: END to HOME\n");

    while (!(READ_REGISTER(GPIO0_IN) & X_HOME))
    {
        if (count >= MAX_STEPS)
        {
            printf("X HOME not detected. Stopping.\n");
            break;
        }

        step_x(0);
        count++;
    }

    printf("X backward steps = %d\n", count);
}

/* Z axis: HOME to END */
void z_home_to_end(void)
{
    int count = 0;

    printf("Z: HOME to END\n");

    while (!(READ_REGISTER(GPIO1_IN) & Z_END))
    {
        if (count >= MAX_STEPS)
        {
            printf("Z END not detected. Stopping.\n");
            break;
        }

        step_z(Z_DIR);
        count++;
    }

    printf("Z forward steps = %d\n", count);
}

/* Z axis: END to HOME */
void z_end_to_home(void)
{
    int count = 0;

    printf("Z: END to HOME\n");

    while (!(READ_REGISTER(GPIO1_IN) & Z_HOME))
    {
        if (count >= MAX_STEPS)
        {
            printf("Z HOME not detected. Stopping.\n");
            break;
        }

        step_z(0);
        count++;
    }

    printf("Z backward steps = %d\n", count);
}

void fw_main(void)
{
    /* Configure motor pins as outputs */
    WRITE_REGISTER(GPIO0_DIR, 0x07);
    WRITE_REGISTER(GPIO1_DIR, 0x1C);

    WRITE_REGISTER(GPIO0_OUT, 0);
    WRITE_REGISTER(GPIO1_OUT, 0);

    printf("FULL SHAFT MOVEMENT STARTED\n");

    /* X axis full travel */
    x_home_to_end();
    x_end_to_home();

    /* Z axis full travel */
    z_home_to_end();
    z_end_to_home();

    /* Disable both motors */
    WRITE_REGISTER(GPIO0_OUT, 0);
    WRITE_REGISTER(GPIO1_OUT, 0);

    printf("FULL SHAFT MOVEMENT COMPLETED\n");
}


