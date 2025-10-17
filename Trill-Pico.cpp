#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/adc.h"
#include "Trill.h"

Trill trill;

int main() {
    sleep_ms(1000);

    // Initialize serial output and I2C
    stdio_init_all();

    sleep_ms(5000);

    // Initialize Trill device
    // setup(i2c_bus, device, i2c_address);
    // if (trill.setup(I2C_PORT, I2C_SDA, I2C_SCL, Trill::SQUARE, 0x28) != 0) {
    if (trill.setup(0, Trill::CRAFT, 0x30) != 0) {
        printf("Failed to initialize Trill device.\n");
        return -1;
    }
    printf("Trill device initialized successfully.\n");

    while (true) {
        // Read touch data from Trill
        if (trill.readI2C() == 0) {
            unsigned int numTouches = trill.getNumTouches();
            printf("Number of touches: %u\n", numTouches);

            // Print touch details
            for (unsigned int i = 0; i < numTouches; i++) {
                float location = trill.touchLocation(i);
                float size = trill.touchSize(i);
                printf("Touch %u: Location = %.2f, Size = %.2f\n", i, location, size);
            }
        } else {
            printf("Failed to read touch data.\n");
        }

        sleep_ms(100);  // Delay between reads
    }
    return 0;
}


// #include <stdio.h>
// #include "pico/stdlib.h"
// #include "hardware/i2c.h"
// #include "hardware/adc.h"
// #include "Trill.h"

// // pin maps
// /*
// 0 = 6
// 1 = 8
// 2 = 7
// 3 = 5
// 4 = 3
// 5 = 2
// 6 = 1
// 7 = 4

// */

// // this defines the i2c bus port and GPIO pins
// #define I2C_PORT i2c0
// #define I2C_SDA 16
// #define I2C_SCL 17

// Trill trill;
// // row 1
// #define CD4051_01_S0 10
// #define CD4051_01_S1 11
// #define CD4051_01_S2 12
// // row 2
// #define CD4051_02_S0 7
// #define CD4051_02_S1 8
// #define CD4051_02_S2 9
// // row 3
// #define CD4051_03_S0 4
// #define CD4051_03_S1 5
// #define CD4051_03_S2 6
// // clock
// #define CD4051_ck_S0 0
// #define CD4051_ck_S1 1
// #define CD4051_ck_S2 2
// // abc
// #define CD4051_abc_S0 13
// #define CD4051_abc_S1 14
// #define CD4051_abc_S2 15
// // abc
// #define CD4051_led_S0 22
// #define CD4051_led_S1 21
// #define CD4051_led_S2 20

// #define CLOCK_DIV 960

// //////////////////////////////////////////////////////////////////////
// // LED for sign of life
// //////////////////////////////////////////////////////////////////////
// //
// // Pico W devices use a GPIO on the WIFI chip for the LED,
// // so when building for Pico W, CYW43_WL_GPIO_LED_PIN will be defined
// #ifdef CYW43_WL_GPIO_LED_PIN
// #include "pico/cyw43_arch.h"
// #endif

// #ifndef LED_DELAY_MS
// #define LED_DELAY_MS 15
// #endif

// // Perform initialisation
// int pico_led_init(void) {
// #if defined(PICO_DEFAULT_LED_PIN)
//     // A device like Pico that uses a GPIO for the LED will define PICO_DEFAULT_LED_PIN
//     // so we can use normal GPIO functionality to turn the led on and off
//     gpio_init(PICO_DEFAULT_LED_PIN);
//     gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);


//     gpio_init(CD4051_01_S0);
//     gpio_init(CD4051_01_S1);
//     gpio_init(CD4051_01_S2);
//     gpio_set_dir(CD4051_01_S0, GPIO_OUT);
//     gpio_set_dir(CD4051_01_S1, GPIO_OUT);
//     gpio_set_dir(CD4051_01_S2, GPIO_OUT);

//     gpio_init(CD4051_02_S0);
//     gpio_init(CD4051_02_S1);
//     gpio_init(CD4051_02_S2);
//     gpio_set_dir(CD4051_02_S0, GPIO_OUT);
//     gpio_set_dir(CD4051_02_S1, GPIO_OUT);
//     gpio_set_dir(CD4051_02_S2, GPIO_OUT);

//     gpio_init(CD4051_ck_S0);
//     gpio_init(CD4051_ck_S1);
//     gpio_init(CD4051_ck_S2);
//     gpio_set_dir(CD4051_ck_S0, GPIO_OUT);
//     gpio_set_dir(CD4051_ck_S1, GPIO_OUT);
//     gpio_set_dir(CD4051_ck_S2, GPIO_OUT);

//     gpio_init(CD4051_03_S0);
//     gpio_init(CD4051_03_S1);
//     gpio_init(CD4051_03_S2);
//     gpio_set_dir(CD4051_03_S0, GPIO_OUT);
//     gpio_set_dir(CD4051_03_S1, GPIO_OUT);
//     gpio_set_dir(CD4051_03_S2, GPIO_OUT);

//     gpio_init(CD4051_abc_S0);
//     gpio_init(CD4051_abc_S1);
//     gpio_init(CD4051_abc_S2);
//     gpio_set_dir(CD4051_abc_S0, GPIO_OUT);
//     gpio_set_dir(CD4051_abc_S1, GPIO_OUT);
//     gpio_set_dir(CD4051_abc_S2, GPIO_OUT);

//     gpio_init(CD4051_led_S0);
//     gpio_init(CD4051_led_S1);
//     gpio_init(CD4051_led_S2);
//     gpio_set_dir(CD4051_led_S0, GPIO_OUT);
//     gpio_set_dir(CD4051_led_S1, GPIO_OUT);
//     gpio_set_dir(CD4051_led_S2, GPIO_OUT);

//     adc_gpio_init(26);
//     adc_select_input(0);

//     // set sample rate
//     adc_set_clkdiv(CLOCK_DIV);


//     return PICO_OK;
// #elif defined(CYW43_WL_GPIO_LED_PIN)
//     // For Pico W devices we need to initialise the driver etc
//     return cyw43_arch_init();
// #endif
// }
// //
// // Turn the led on or off
// void pico_set_led(bool led_on) {
// #if defined(PICO_DEFAULT_LED_PIN)
//     // Just set the GPIO on or off
//     gpio_put(PICO_DEFAULT_LED_PIN, led_on);
// #elif defined(CYW43_WL_GPIO_LED_PIN)
//     // Ask the wifi "driver" to set the GPIO on or off
//     cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, led_on);
// #endif
// }

// bool state = true;

// int main() {
    
//     sleep_ms(500);

//     adc_init();

//     sleep_ms(500);

//     // Initialize serial output and I2C
//     stdio_init_all();
//     sleep_ms(500);
//     i2c_init(I2C_PORT, 400 * 1000);  // 400 kHz
//     gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);  // SDA
//     gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);  // SCL

//     sleep_ms(500);

//     pico_led_init();
//     stdio_init_all();

//     sleep_ms(5000);

//     int count = 0;
//     int row = 0;

//     bool control[8][3] = {
//         {false, false, false},
//         {true, false, false},
//         {false, true, false},
//         {true, true, false},
//         {false, false, true},
//         {true, false, true},
//         {false, true, true},
//         {true, true, true},
//     };

//     int pinmap[8] = {5, 7, 6, 4, 2, 1, 0, 3};

//     // Initialize Trill device
//     // setup(unsigned int i2c_bus, Device device, uint8_t i2c_address)
//     if (trill.setup(0, Trill::CRAFT, 0x30) != 0) {
//         // printf("Failed to initialize Trill device.\n");
//         return -1;
//     }
//     // printf("Trill device initialized successfully.\n");

    
//     trill.setMode(Trill::RAW);
//     trill.printDetails();

//     while (true) {

//         float touch_location = 0;

//         // Read touch data from Trill
//         if (trill.readI2C() == 0) {
//             unsigned int numTouches = trill.getNumTouches();
//             // printf("Number of touches: %u\n", numTouches);

//             // Print touch details
//             for (unsigned int i = 0; i < numTouches; i++) {
//                 float location = trill.touchLocation(i);
//                 float size = trill.touchSize(i);
//                 printf("Touch %u: Location = %.2f, Size = %.2f\n", i, location, size);
//             }
//         } else {
//             // printf("Failed to read touch data.\n");
//         }

//         pico_set_led(state);
//         state = !state;

//         // printf("touch_location: %f\n", touch_location);

//         // touch_location = touch_location > 1.0 ? 1.0 : touch_location;
//         // int stage = (int)(touch_location * 7.0);
//         // printf("stage: %d\n", stage);



//         count++;
//         count = count > 7 ? 0 : count;
//         if (count == 0) {
//             row++;
//             row = row > 2 ? 0 : row;
//         }
//         // printf("count: %d\n", count);


//         // count = 0;

//         int pin = pinmap[count];

//         gpio_put(CD4051_01_S0, control[pin][0]);
//         gpio_put(CD4051_01_S1, control[pin][1]);
//         gpio_put(CD4051_01_S2, control[pin][2]);

//         gpio_put(CD4051_02_S0, control[pin][0]);
//         gpio_put(CD4051_02_S1, control[pin][1]);
//         gpio_put(CD4051_02_S2, control[pin][2]);

//         gpio_put(CD4051_03_S0, control[pin][0]);
//         gpio_put(CD4051_03_S1, control[pin][1]);
//         gpio_put(CD4051_03_S2, control[pin][2]);

//         gpio_put(CD4051_abc_S0, control[row][0]);
//         gpio_put(CD4051_abc_S1, control[row][1]);
//         gpio_put(CD4051_abc_S2, control[row][2]);

//         gpio_put(CD4051_led_S0, control[count][0]);
//         gpio_put(CD4051_led_S1, control[count][1]);
//         gpio_put(CD4051_led_S2, control[count][2]);

//         const float conversion_factor = 100.0f / (1 << 12);
//         uint16_t result = adc_read();
//         // printf("Raw value: 0x%03x, voltage: %f V\n", result, 100.0f - result * conversion_factor);


//         sleep_ms(250);  // Delay between reads
        

//     }
//     return 0;
// }
