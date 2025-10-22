#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/adc.h"
#include "hardware/pwm.h"
#include "Trill.h"

// pin maps
/*
0 = 6
1 = 8
2 = 7
3 = 5
4 = 3
5 = 2
6 = 1
7 = 4
*/

// touch maps
/*
 *  0 = 0
 *  1 = 1
 *  3 = 2
 *  4 = 3
 *  6 = 4
 *  7/8 = 5
 *  9 = 6
 *  10/11 = 7
*/

// this defines the i2c bus port and GPIO pins
#define I2C_PORT i2c0
#define I2C_SDA 16
#define I2C_SCL 17

Trill trill;
//////////////////////////////////////////////////////////////////////
// 4051s
//////////////////////////////////////////////////////////////////////
// row 1
#define CD4051_01_S0 10
#define CD4051_01_S1 11
#define CD4051_01_S2 12
// row 2
#define CD4051_02_S0 7
#define CD4051_02_S1 8
#define CD4051_02_S2 9
// row 3
#define CD4051_03_S0 4
#define CD4051_03_S1 5
#define CD4051_03_S2 6
// clock
#define CD4051_ck_S0 0
#define CD4051_ck_S1 1
#define CD4051_ck_S2 2
// abc
#define CD4051_abc_S0 13
#define CD4051_abc_S1 14
#define CD4051_abc_S2 15
// led
#define CD4051_led_S0 22
#define CD4051_led_S1 21
#define CD4051_led_S2 20

//////////////////////////////////////////////////////////////////////
// ADCs
//////////////////////////////////////////////////////////////////////
#define CLOCK_INPUT 3
#define ADC_SR 960

//////////////////////////////////////////////////////////////////////
// PWMs
//////////////////////////////////////////////////////////////////////
#define PWM_PRESS 19

//////////////////////////////////////////////////////////////////////
// LED for sign of life
//////////////////////////////////////////////////////////////////////
//
// Pico W devices use a GPIO on the WIFI chip for the LED,
// so when building for Pico W, CYW43_WL_GPIO_LED_PIN will be defined
#ifdef CYW43_WL_GPIO_LED_PIN
#include "pico/cyw43_arch.h"
#endif

#ifndef LED_DELAY_MS
#define LED_DELAY_MS 15
#endif

// Perform initialisation
int pico_led_init(void) {
#if defined(PICO_DEFAULT_LED_PIN)
    // A device like Pico that uses a GPIO for the LED will define PICO_DEFAULT_LED_PIN
    // so we can use normal GPIO functionality to turn the led on and off
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    gpio_init(CLOCK_INPUT);
    gpio_set_dir(CLOCK_INPUT, GPIO_IN);

    gpio_set_function(PWM_PRESS, GPIO_FUNC_PWM);
    uint slice_num = pwm_gpio_to_slice_num(PWM_PRESS);

    pwm_set_wrap(slice_num, 99);
    // pwm_set_chan_level(slice_num, PWM_CHAN_A, 0);
    pwm_set_chan_level(slice_num, PWM_CHAN_B, 8);
    pwm_set_enabled(slice_num, true);


    gpio_init(CD4051_01_S0);
    gpio_init(CD4051_01_S1);
    gpio_init(CD4051_01_S2);
    gpio_set_dir(CD4051_01_S0, GPIO_OUT);
    gpio_set_dir(CD4051_01_S1, GPIO_OUT);
    gpio_set_dir(CD4051_01_S2, GPIO_OUT);

    gpio_init(CD4051_02_S0);
    gpio_init(CD4051_02_S1);
    gpio_init(CD4051_02_S2);
    gpio_set_dir(CD4051_02_S0, GPIO_OUT);
    gpio_set_dir(CD4051_02_S1, GPIO_OUT);
    gpio_set_dir(CD4051_02_S2, GPIO_OUT);

    gpio_init(CD4051_ck_S0);
    gpio_init(CD4051_ck_S1);
    gpio_init(CD4051_ck_S2);
    gpio_set_dir(CD4051_ck_S0, GPIO_OUT);
    gpio_set_dir(CD4051_ck_S1, GPIO_OUT);
    gpio_set_dir(CD4051_ck_S2, GPIO_OUT);

    gpio_init(CD4051_03_S0);
    gpio_init(CD4051_03_S1);
    gpio_init(CD4051_03_S2);
    gpio_set_dir(CD4051_03_S0, GPIO_OUT);
    gpio_set_dir(CD4051_03_S1, GPIO_OUT);
    gpio_set_dir(CD4051_03_S2, GPIO_OUT);

    gpio_init(CD4051_abc_S0);
    gpio_init(CD4051_abc_S1);
    gpio_init(CD4051_abc_S2);
    gpio_set_dir(CD4051_abc_S0, GPIO_OUT);
    gpio_set_dir(CD4051_abc_S1, GPIO_OUT);
    gpio_set_dir(CD4051_abc_S2, GPIO_OUT);

    gpio_init(CD4051_led_S0);
    gpio_init(CD4051_led_S1);
    gpio_init(CD4051_led_S2);
    gpio_set_dir(CD4051_led_S0, GPIO_OUT);
    gpio_set_dir(CD4051_led_S1, GPIO_OUT);
    gpio_set_dir(CD4051_led_S2, GPIO_OUT);

    adc_gpio_init(26);
    adc_select_input(0);

    // set sample rate
    adc_set_clkdiv(ADC_SR);


    return PICO_OK;
#elif defined(CYW43_WL_GPIO_LED_PIN)
    // For Pico W devices we need to initialise the driver etc
    return cyw43_arch_init();
#endif
}
//
// Turn the led on or off
void pico_set_led(bool led_on) {
#if defined(PICO_DEFAULT_LED_PIN)
    // Just set the GPIO on or off
    gpio_put(PICO_DEFAULT_LED_PIN, led_on);
#elif defined(CYW43_WL_GPIO_LED_PIN)
    // Ask the wifi "driver" to set the GPIO on or off
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, led_on);
#endif
}

bool state = true;
int press = 0;
int kpos = 0;
int pPos = 0;
int ppPos = 0;

// touch maps
/*
 *  0 = 0
 *  1 = 1
 *  3 = 2
 *  4 = 3
 *  6 = 4
 *  7/8 = 5
 *  9 = 6
 *  10/11 = 7
*/

int mapTouchPos(int pos, int prev) {
    switch (pos)
    {
    case 0:
    case 1:
        return pos;
    case 3:
        return 2;
    case 4:
        return 3;
    case 6:
        return 4;
    case 7:
    case 8:
        return 5;
    case 9:
        return 6;
    case 10:
    case 11:
        return 7;
    default:
        return prev;
    }
}

int readRegister[16] = {};

bool processReads(int input) {

    for (size_t j = 15; j > 0; j--)
    {
        readRegister[j] = readRegister[j-1];
    }
    
    readRegister[0] = input;

    for (size_t i = 1; i < 16; i++)
    {
        if (input != readRegister[i])
            return false;
    }
        
    return true;
}

int main() {

    pico_set_led(true);

    bool clockStates[8] = {false, false, false, false, false, false, false, false};
    bool pClockStates[8] = {false, false, false, false, false, false, false, false};
    int clockSelect = 0;

    sleep_ms(500);

    adc_init();

    sleep_ms(500);

    // Initialize serial output and I2C
    stdio_init_all();
    sleep_ms(500);
    i2c_init(I2C_PORT, 400 * 1000);  // 400 kHz
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);  // SDA
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);  // SCL

    sleep_ms(500);

    pico_led_init();
    stdio_init_all();

    sleep_ms(5000);

    int count = 0;
    int counters[4] = {0, 0, 0, 0};
    int presses[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    int row = 0;
    int accum = 0;

    bool control[8][3] = {
        {false, false, false},
        {true, false, false},
        {false, true, false},
        {true, true, false},
        {false, false, true},
        {true, false, true},
        {false, true, true},
        {true, true, true},
    };

    int pinmap[8] = {5, 7, 6, 4, 2, 1, 0, 3};

    // Initialize Trill device
    if (trill.setup(I2C_PORT, I2C_SDA, I2C_SCL, Trill::CRAFT, 0x30) != 0) {
        // printf("Failed to initialize Trill device.\n");
        return -1;
    }
    // printf("Trill device initialized successfully.\n");

    
    trill.setMode(Trill::RAW);
    printf("%d", trill.setPrescaler(8));
    // printf("%d", trill.setNoiseThreshold(0.05));
    trill.printDetails();

    sleep_ms(500);
    printf("beginning main loop");

    uint8_t* touchdata = {};
    

    while (true) {

        clockSelect++;
        clockSelect = clockSelect > 7 ? 0 : clockSelect;

        gpio_put(CD4051_ck_S0, control[clockSelect][0]);
        gpio_put(CD4051_ck_S1, control[clockSelect][1]);
        gpio_put(CD4051_ck_S2, control[clockSelect][2]);

        clockStates[clockSelect] = !gpio_get(CLOCK_INPUT);
        
        if (clockStates[clockSelect] != pClockStates[clockSelect] && clockStates[clockSelect] == true) {
            if (clockSelect < 3) {
                counters[clockSelect]++;
                counters[clockSelect] = counters[clockSelect] > 7 ? 0 : counters[clockSelect];
            } else if (clockSelect == 3) {
                for (size_t i = 0; i < 3; i++)
                {
                    counters[i]++;
                    counters[i] = counters[i] > 7 ? 0 : counters[i];
                }
                
            } else if (clockSelect == 4) {
                row++;
                row = row > 2 ? 0 : row;
            } else if (clockSelect == 5) {
                row--;
                row = row < 0 ? 2 : row;
            }
        }

        // Read touch data from Trill
        if (trill.readI2C() == 0) {
            touchdata = trill.getTouchData();
        } else {
            printf("Failed to read touch data.\n");
        }

        int pin = pinmap[kpos];
        int pinA = pinmap[counters[0]];
        int pinB = pinmap[counters[1]];
        int pinC = pinmap[counters[2]];

        int smooth = 0;

        if (clockSelect == 5) {
            press = touchdata[10] << 2;
            press = press > 50 ? 50 : press;

            

            for (size_t j = 8; j > 0; j--)
            {
                presses[j] = presses[j-1];
                smooth += presses[j];
            }
            presses[0] = press;
            smooth += press;
            uint slice_num = pwm_gpio_to_slice_num(PWM_PRESS);
            pwm_set_chan_level(slice_num, PWM_CHAN_B, smooth / 8);
        }
        

        gpio_put(CD4051_01_S0, control[pinA][0]);
        gpio_put(CD4051_01_S1, control[pinA][1]);
        gpio_put(CD4051_01_S2, control[pinA][2]);

        gpio_put(CD4051_02_S0, control[pinB][0]);
        gpio_put(CD4051_02_S1, control[pinB][1]);
        gpio_put(CD4051_02_S2, control[pinB][2]);

        gpio_put(CD4051_03_S0, control[pinC][0]);
        gpio_put(CD4051_03_S1, control[pinC][1]);
        gpio_put(CD4051_03_S2, control[pinC][2]);

        gpio_put(CD4051_abc_S0, control[row][0]);
        gpio_put(CD4051_abc_S1, control[row][1]);
        gpio_put(CD4051_abc_S2, control[row][2]);

        gpio_put(CD4051_led_S0, control[kpos][0]);
        gpio_put(CD4051_led_S1, control[kpos][1]);
        gpio_put(CD4051_led_S2, control[kpos][2]);

        const float conversion_factor = 100.0f / (1 << 12);
        uint16_t result = adc_read();
        // printf("Raw value: 0x%03x, voltage: %f V\n", result, 100.0f - result * conversion_factor);

        
        // pwm range is 0 - 16535 aka 0-10V
        //

        int read = mapTouchPos((touchdata[0]), ppPos);
        if (read != 255 && processReads(read)) {
            kpos = read;
        }

        ppPos = kpos;
        pClockStates[clockSelect] = clockStates[clockSelect];


        

        sleep_ms(0.1);  // Delay between reads
    }
    return 0;
}
