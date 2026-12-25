
#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define BME_ADDRESS 0x76

typedef struct {
  uint8_t regs[256];
  uint8_t reg;
  bool expecting_reg;
} chip_state_t;

static bool on_i2c_connect(void *user_data, uint32_t address, bool read) {
  chip_state_t *chip = (chip_state_t *)user_data;
  chip->expecting_reg = !read;
  return address == BME_ADDRESS;
}

static uint8_t on_i2c_read(void *user_data) {
  chip_state_t *chip = (chip_state_t *)user_data;
  return chip->regs[chip->reg++];
}

static bool on_i2c_write(void *user_data, uint8_t data) {
  chip_state_t *chip = (chip_state_t *)user_data;

  if (chip->expecting_reg) {
    chip->reg = data;
    chip->expecting_reg = false;
  } else {
    chip->regs[chip->reg++] = data;
  }

  return true;
}

static void on_i2c_disconnect(void *user_data) {
  (void)user_data;
}

void chip_init(void) {
  chip_state_t *chip = calloc(1, sizeof(chip_state_t));

  if (!chip) {
    return;
  }

  // BME280 chip identification
  chip->regs[0xD0] = 0x60;

  // Temperature calibration
  uint8_t calibration[] = {
    0x70, 0x6B, 0x43, 0x67, 0x18, 0xFC,
    0x7D, 0x8E, 0x43, 0xD6, 0xD0, 0x0B,
    0x27, 0x0B, 0x8C, 0x00, 0xF9, 0xFF,
    0x8C, 0x3C, 0xF8, 0xC6, 0x70, 0x17
  };

  for (int i = 0; i < 24; i++) {
    chip->regs[0x88 + i] = calibration[i];
  }

  // Humidity calibration
  chip->regs[0xA1] = 75;
  chip->regs[0xE1] = 0x6A;
  chip->regs[0xE2] = 0x01;
  chip->regs[0xE3] = 0x00;
  chip->regs[0xE4] = 0x14;
  chip->regs[0xE5] = 0x52;
  chip->regs[0xE6] = 0x03;
  chip->regs[0xE7] = 0x1E;

  // Simulated measurement data
  chip->regs[0xF7] = 0x65;
  chip->regs[0xF8] = 0x5A;
  chip->regs[0xF9] = 0xC0;

  chip->regs[0xFA] = 0x7E;
  chip->regs[0xFB] = 0xED;
  chip->regs[0xFC] = 0x00;

  chip->regs[0xFD] = 0x75;
  chip->regs[0xFE] = 0x30;

  // Sensor status and configuration
  chip->regs[0xF3] = 0x00;

  const i2c_config_t i2c_config = {
    .address = BME_ADDRESS,
    .scl = pin_init("SCL", INPUT_PULLUP),
    .sda = pin_init("SDA", INPUT_PULLUP),
    .connect = on_i2c_connect,
    .read = on_i2c_read,
    .write = on_i2c_write,
    .disconnect = on_i2c_disconnect,
    .user_data = chip,
  };

  i2c_init((i2c_config_t *)&i2c_config);

  printf("BME280 I2C simulator initialized\n");
}
