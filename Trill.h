#pragma once

#ifndef TRILL_H
#define TRILL_H

#include "hardware/i2c.h" // Use the Pico SDK I2C library
#include <stdint.h>
#include <vector> // Include std::vector
#include <string.h>

/**
 * Trill library adapted for Raspberry Pi Pico.
 * Communicates with Trill sensors using I2C.
 */

class Trill
{
public:
    // Acquisition modes
    typedef enum
    {
        AUTO = -1,    /**< Auto mode: automatically set based on the device type */
        CENTROID = 0, /**< Centroid mode: detect discrete touches */
        RAW = 1,      /**< Raw mode */
        BASELINE = 2, /**< Baseline mode */
        DIFF = 3      /**< Differential mode */
    } Mode;

    // Types of Trill devices
    typedef enum
    {
        NONE = -1,  ///< No device
        ANY = 0,    ///< Any valid device of unknown type
        BAR = 1,    ///< Trill Bar
        SQUARE = 2, ///< Trill Square
        CRAFT = 3,  ///< Trill Craft
        RING = 4,   ///< Trill Ring
        HEX = 5,    ///< Trill Hex
        FLEX = 6,   ///< Trill Flex
        UNKNOWN = ANY
    } Device;

private:
    i2c_inst_t *i2c;                 // I2C instance (i2c0 or i2c1)
    uint8_t i2c_address;             // I2C address of the device
    Mode mode;                       // Current mode of the device
    Device device_type;              // Type of Trill device connected
    uint8_t firmware_version;        // Firmware version
    std::vector<uint8_t> dataBuffer; // Use std::vector for dynamic buffer
    unsigned int numChannels;        // Number of capacitive channels
    float posRescale, sizeRescale;   // Rescaling factors

    // Helper functions
    int writeBytes(uint8_t *data, size_t size);
    int readBytes(uint8_t offset, uint8_t *data, size_t size);

public:
    Trill();
    ~Trill();

    // Setup functions
    int setup(i2c_inst_t *i2c, uint sda_pin, uint scl_pin, Device device, uint8_t i2c_address = 0x20);

    // Device functions
    int identify();
    Device getDeviceType() const { return device_type; }
    Mode getMode() const { return mode; }
    int setMode(Mode mode);

    // Data functions
    int readI2C();
    unsigned int getNumTouches();
    float touchLocation(uint8_t touch_num);
    float touchSize(uint8_t touch_num);

    uint8_t* getTouchData();

    // Utility functions
    void printDetails();
    /**
	* Set the prescaler value for the capacitive scanning.
	* This triggers a call to `CSD_SetPrescaler(prescaler)`
	* on the device.
	*
	* @param prescaler The prescaler value. Valid values are
	* between 0 and 8, inclusive, and map directly to values
	* `CSD_PRESCALER_1` to `CSD_PRESCALER_256`.
	* \copydoc TAGS_canonical_return
    */
	int setPrescaler(uint8_t prescaler);
    /**
		 * Set the noise threshold for the capacitive channels.
		 *
		 * When a channel's scan returns a value smaller than the
		 * threshold, its value is set to 0.
		 *
		 * @param threshold the noise threshold level. Valid values are
		 * between 0 and `255.0/(1 << numBits)`.
		 * The value is internally converted to an 8-bit integer by
		 * multiplying it times `1 << numBits` before being sent to the device.
		 * On the device, the received value is used to set the
		 * `CSD_bNoiseThreshold` variable.
		 * @return 0 on success, or an error code otherwise.
		 */
		int setNoiseThreshold(float threshold);

    std::vector<float> rawData;
};
#endif // TRILL_H
