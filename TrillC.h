// #pragma once

// #ifndef TRILL_H
// #define TRILL_H

// #include "hardware/i2c.h" // Use the Pico SDK I2C library
// #include <stdint.h>
// #include <vector> // Include std::vector
// #include <string.h>

// /**
//  * Trill library adapted for Raspberry Pi Pico.
//  * Communicates with Trill sensors using I2C.
//  */

// class Trill
// {
// public:
//     // Acquisition modes
//     typedef enum
//     {
//         AUTO = -1,    /**< Auto mode: automatically set based on the device type */
//         CENTROID = 0, /**< Centroid mode: detect discrete touches */
//         RAW = 1,      /**< Raw mode */
//         BASELINE = 2, /**< Baseline mode */
//         DIFF = 3      /**< Differential mode */
//     } Mode;

//     // Types of Trill devices
//     typedef enum
//     {
//         NONE = -1,  ///< No device
//         ANY = 0,    ///< Any valid device of unknown type
//         BAR = 1,    ///< Trill Bar
//         SQUARE = 2, ///< Trill Square
//         CRAFT = 3,  ///< Trill Craft
//         RING = 4,   ///< Trill Ring
//         HEX = 5,    ///< Trill Hex
//         FLEX = 6,   ///< Trill Flex
//         UNKNOWN = ANY
//     } Device;

//     /**
// 		 * Controls when the EVT pin will be set when a new frame is
// 		 * available. In this context, the meaning "activity is detected"
// 		 * depends on the #Mode in which the device is:
// 		 * - in #CENTROID mode, activity is detected if one or more
// 		 *   touches are detected
// 		 * - in any other mode, activity is detected if any channel
// 		 *   after formatting is non-zero.
// 		 */
// 		typedef enum {
// 			kEventModeTouch = 0, ///< Only set the EVT pin if activity is detected in the current frame
// 			kEventModeChange = 1, ///< Only set the EVT pin if activity is detected in the current or past frame
// 			kEventModeAlways = 2, ///< Set the EVT pin every time a new frame is available
// 		} EventMode;

//     /**
// 		 *
// 		 */
// 		typedef enum {
// 			kScanTriggerDisabled = 0x0, ///< Do not scan capacitive channels.
// 			kScanTriggerI2c = 0x1, ///< Scan capacitive channels after every I2C transaction
// 			kScanTriggerTimer = 0x2, ///< Scan capacitive channels every time the timer set by setAutoScanInterval() expires
// 			kScanTriggerI2cOrTimer = 0x3, ///< Scan capacitive channels after every I2C transaction or when timer expires, whichever comes first.
// 		} ScanTriggerMode;

// private:
//     i2c_inst_t *i2c;                 // I2C instance (i2c0 or i2c1)
//     uint8_t i2c_address;             // I2C address of the device
//     Mode mode;                       // Current mode of the device
//     Device device_type;              // Type of Trill device connected
//     uint8_t firmware_version;        // Firmware version
//     std::vector<uint8_t> dataBuffer; // Use std::vector for dynamic buffer
//     unsigned int numChannels;        // Number of capacitive channels
//     float posRescale, sizeRescale;   // Rescaling factors

//     // Helper functions
//     int writeBytes(uint8_t *data, size_t size);
//     int readBytes(uint8_t offset, uint8_t *data, size_t size);

// public:
// /**
// 		 * @name RAW, BASELINE or DIFF mode
// 		 * When the device is in #RAW, #BASELINE, or #DIFF mode, the
// 		 * readings from the individual sensing channels are accessed
// 		 * through #rawData.
// 		 * @{
// 		 * @class TAGS_canonical_return
// 		 * @return 0 on success or an error code otherwise.
// 		 *
// 		 * @class TAGS_firmware_3_error
// 		 * \note This feature is only available with devices starting
// 		 * from firmware version 3. On older devices calling this
// 		 * function has no effect and it will return an error.
// 		 *
// 		 * @class TAGS_firmware_3_undef
// 		 * \note This feature is only available with devices starting from firmware
// 		 * version 3. On older devices calling this function has no effect and its
// 		 * return value is undefined.
// 		 */
// 		/**
// 		 * An array containing the readings from the device's
// 		 * channel  when the device is in
// 		 * #RAW, #BASELINE or #DIFF mode.
// 		 *
// 		 * The type of data it contains depend on the device mode:
// 		 * - #RAW: the #rawData array contains
// 		 *   the raw readings of each individual capacitive sensing
// 		 *   channel. This corresponds to `CSD_waSnsResult`.
// 		 * - #BASELINE:the #rawData
// 		 *   array contains the baseline readings of each individual
// 		 *   capacitive sensing channel.
// 		 *   This corresponds to `CSD_waSnsBaseline`.
// 		 * - #DIFF: the #rawData array
// 		 *   contains differential readings between the baseline and
// 		 *   the raw reading. This corresponds to `CSD_waSnsDiff`.
// 		 */
// 		std::vector<float> rawData;
// 		/** @} */

// 		/**
// 		 * An array containing the valid values for the speed parameter
// 		 * in setScanSettings()
// 		 */
// 		static constexpr uint8_t speedValues[4] = {0, 1, 2, 3};
// 		/**
// 		 * The maximum value for the setPrescaler() method
// 		 */
// 		static constexpr uint8_t prescalerMax = 8;
    
//     Trill();
//     ~Trill();

//     // Setup functions
//     int setup(i2c_inst_t *i2c, uint sda_pin, uint scl_pin, Device device, uint8_t i2c_address = 0x20);

//     // Device functions
//     int identify();
//     Device getDeviceType() const { return device_type; }
//     Mode getMode() const { return mode; }
//     int setMode(Mode mode);

//     // Data functions
//     int readI2C();
//     unsigned int getNumTouches();
//     float touchLocation(uint8_t touch_num);
//     float touchSize(uint8_t touch_num);

//     // Utility functions
//     void printDetails();
// };
// #endif // TRILL_H
