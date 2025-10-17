#pragma once

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include "hardware/i2c.h"
#include "pico/stdlib.h"

// #define I2C_PORT i2c0
#define I2C_SDA 0
#define I2C_SCL 1

typedef unsigned char i2c_char_t;

class I2c
{

protected:
	int i2C_address;
  // i2c_inst_t* i2C_bus;
	ssize_t readBytes(u_int8_t *buf, size_t count);
	ssize_t writeBytes(u_int8_t *buf, u_int8_t count);
	enum { kTimeout = 10 };
	// I2C_HandleTypeDef* hi2c;
public:
	I2c(){};
	I2c(I2c&&) = delete;
	int initI2C_RW(u_int8_t bus, int address, int file = -1);
	int closeI2C();

	virtual ~I2c();

};

inline int I2c::initI2C_RW(u_int8_t bus, int address, int fileHnd)
{

  printf("i2c initializing\n");

  i2c_init(i2c0, 400 * 1000);  // 400 kHz
  gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
  gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
  gpio_pull_up(I2C_SDA);
  gpio_pull_up(I2C_SCL);

  // extern I2C_HandleTypeDef hi2c2;
  // hi2c = &hi2c2;
  i2C_address = address;
  // i2C_bus = bus;
	return 0;
}

inline int I2c::closeI2C()
{
	return 0;
}

inline ssize_t I2c::readBytes(u_int8_t *buf, size_t count)
{
  // // Set read offset
  // int result = i2c_write_blocking(i2c0, i2C_address, &offset, 1, true);
  // if (result < 0)
  // {
  //   printf("Failed to set read offset.\n");
  //   return result;
  // }

  // Read data
  int result = i2c_read_blocking(i2c0, i2C_address, buf, count, false);
  if (result < 0)
  {
    printf("I2C read failed.\n");
  }
  return result;
}

inline ssize_t I2c::writeBytes(u_int8_t *buf, u_int8_t count)
{

  // int result = i2c_write_blocking(I2C_PORT, 0x30, buf, count, false);
  int result = i2c_write_blocking(i2c0, i2C_address, buf, count, false);
  if (result < 0)
  {
    printf("I2C write failed.\n");
  }
  return result;
}

inline I2c::~I2c(){}

inline int usleep(useconds_t us)
{
  sleep_ms(us);
  return 0;
}