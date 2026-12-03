#include "halo.h"

/* PWM Registers */
#define PWM_CH8_PERIOD     0x10400078
#define PWM_CH8_ON_OFF     0x1040007C
#define PWM_CH8_CTRL       0x10400070
#define PWM_GLOBAL_CTRL    0x10400080

/* RGB LED */
#define R_ON()  WRITE_REGISTER(0x10180400, 1)
#define G_OFF() WRITE_REGISTER(0x10180100, 0)

/* Pirates of the Caribbean ARR values @ 40 MHz timer clock */
#define ARR_A5    45455   // 880.00 Hz
#define ARR_C6    38223   // 1046.50 Hz
#define ARR_D6    34052   // 1174.66 Hz
#define ARR_E6    30338   // 1318.51 Hz
#define ARR_F6    28635   // 1396.91 Hz
#define ARR_G6    25511   // 1567.98 Hz
#define ARR_A6    22727   // 1760.00 Hz
#define ARR_AS6   21452   // 1864.66 Hz (Bb6)
#define ARR_C7    19111   // 2093.00 Hz
#define ARR_D7    17026   // 2349.32 Hz
#define ARR_REST  0

static void pwm_init(void)
{
    WRITE_REGISTER(PWM_GLOBAL_CTRL, 0x01);

    WRITE_REGISTER(PWM_CH8_PERIOD, ARR_REST);
    WRITE_REGISTER(PWM_CH8_ON_OFF, ARR_REST);
    WRITE_REGISTER(PWM_CH8_CTRL, 0x02);
}

static void gpio_init(void)
{
    /* Configure RGB and RYG LEDs */
    WRITE_REGISTER(0x100C0000, 0x07);
    WRITE_REGISTER(0x101C0000, 0x01C0);
}

static void set_tune(unsigned int arr)
{
    WRITE_REGISTER(PWM_CH8_PERIOD, arr);
    WRITE_REGISTER(PWM_CH8_ON_OFF, arr / 2);
}

int fw_main(void)
{
    /* Initialization */
    pwm_init();
    gpio_init();
    G_OFF();
    R_ON();

    delay_us(100);

    while (1)
    {
        /* Pickup: A5 - C6 */
        set_tune(ARR_A5);   delay_us(100);
        set_tune(ARR_C6);   delay_us(100);

        /* Phrase 1: D6 - D6 - D6 - E6 - F6 - F6 - F6 - G6 - E6 - E6 - D6 - C6 - C6 - D6 */
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_E6);   delay_us(100);

        set_tune(ARR_F6);   delay_us(100);
        set_tune(ARR_F6);   delay_us(100);
        set_tune(ARR_F6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_F6);   delay_us(100);
        set_tune(ARR_G6);   delay_us(100);

        set_tune(ARR_E6);   delay_us(100);
        set_tune(ARR_E6);   delay_us(100);
        set_tune(ARR_E6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_C6);   delay_us(100);

        set_tune(ARR_C6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_A5);   delay_us(100);
        set_tune(ARR_C6);   delay_us(100);

        /* Phrase 2: D6 - D6 - D6 - E6 - F6 - F6 - F6 - G6 - E6 - E6 - D6 - C6 - D6 */
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_E6);   delay_us(100);

        set_tune(ARR_F6);   delay_us(100);
        set_tune(ARR_F6);   delay_us(100);
        set_tune(ARR_F6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_F6);   delay_us(100);
        set_tune(ARR_G6);   delay_us(100);

        set_tune(ARR_E6);   delay_us(100);
        set_tune(ARR_E6);   delay_us(100);
        set_tune(ARR_E6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_C6);   delay_us(100);

        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_A5);   delay_us(100);
        set_tune(ARR_C6);   delay_us(100);

        /* Phrase 3 (High Section): D6 - D6 - D6 - F6 - G6 - G6 - G6 - A6 - Bb6 - Bb6 - A6 - G6 - A6 - D6 */
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_F6);   delay_us(100);

        set_tune(ARR_G6);   delay_us(100);
        set_tune(ARR_G6);   delay_us(100);
        set_tune(ARR_G6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_G6);   delay_us(100);
        set_tune(ARR_A6);   delay_us(100);

        set_tune(ARR_AS6);  delay_us(100);
        set_tune(ARR_AS6);  delay_us(100);
        set_tune(ARR_AS6);  delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_AS6);  delay_us(100);
        set_tune(ARR_A6);   delay_us(100);

        set_tune(ARR_G6);   delay_us(100);
        set_tune(ARR_A6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_REST); delay_us(100);

        /* Phrase 4 (Ending): D6 - E6 - F6 - F6 - G6 - A6 - D6 - D6 - F6 - E6 - E6 - F6 - D6 - E6 */
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_E6);   delay_us(100);
        set_tune(ARR_F6);   delay_us(100);
        set_tune(ARR_F6);   delay_us(100);
        set_tune(ARR_G6);   delay_us(100);
        set_tune(ARR_A6);   delay_us(100);

        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_D6);   delay_us(100);
        set_tune(ARR_F6);   delay_us(100);

        set_tune(ARR_E6);   delay_us(100);
        set_tune(ARR_E6);   delay_us(100);
        set_tune(ARR_E6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_F6);   delay_us(100);
        set_tune(ARR_D6);   delay_us(100);

        set_tune(ARR_E6);   delay_us(100);
        set_tune(ARR_E6);   delay_us(100);
        set_tune(ARR_E6);   delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_REST); delay_us(100);
        set_tune(ARR_REST); delay_us(100);
    }

    return 0;
}