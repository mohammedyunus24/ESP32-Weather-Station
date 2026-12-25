# ESP32 BME280 Weather Station

## Project Overview

This project is an ESP32-based Weather Station developed using the Wokwi simulator. It uses a simulated BME280 sensor to obtain temperature, humidity, and atmospheric pressure readings and displays the results on a 20×4 I2C LCD.

The project also displays sensor readings in the Arduino Serial Monitor.

## Features

- Temperature monitoring (°C)
- Humidity monitoring (%)
- Atmospheric pressure monitoring (hPa)
- Real-time display through a 20×4 I2C LCD
- Serial Monitor output
- I2C communication using ESP32

## Components Used

| Component | Quantity |
|---|---:|
| ESP32 DevKit V1 | 1 |
| BME280 simulated sensor | 1 |
| 20×4 I2C LCD | 1 |
| Wokwi Simulator | 1 |

## Circuit Connections

### BME280 to ESP32

| BME280 | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

### LCD to ESP32

| LCD | ESP32 |
|---|---|
| VCC | VIN |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

## Software and Libraries

- Arduino C++
- Wokwi Simulator
- Adafruit BME280 Library
- Adafruit Unified Sensor Library
- LiquidCrystal I2C Library

## Working Principle

1. The ESP32 initializes I2C communication.
2. The BME280 simulator is initialized using I2C address `0x76`.
3. Temperature, humidity, and pressure readings are retrieved.
4. The readings are displayed on the 20×4 LCD.
5. The same readings are printed in the Serial Monitor every two seconds.

## Simulation Results

Example readings obtained during simulation:

| Parameter | Reading |
|---|---:|
| Temperature | 25.08 °C |
| Humidity | 51.75% |
| Pressure | 1006.53 hPa |

### LCD Output

```text
WEATHER STATION
Temp: 25.08 C
Humidity: 51.75 %
Pressure: 1006.53 hPa
```

**Note:** The BME280 is implemented as a Wokwi custom-chip simulation with fixed sample readings. These values are for simulation and testing, not actual environmental measurements.

## Project Files

- `sketch.ino` – Main ESP32 program
- `diagram.json` – Circuit configuration
- `bme280.chip.c` – Custom BME280 simulation implementation
- `bme280.chip.json` – Custom-chip configuration
- `libraries.txt` – Required Arduino libraries

## Future Improvements

- Add an OLED display.
- Add Wi-Fi connectivity using ESP32.
- Upload weather readings to an IoT dashboard.
- Implement data logging.
- Test with a physical BME280 sensor.

## Conclusion

This project demonstrates ESP32-based sensor communication, I2C interfacing, and LCD data visualization through simulation. It provides practical experience with embedded systems and IoT fundamentals.

---

**Project Category:** Embedded Systems / IoT  
**Platform:** ESP32  
**Simulation:** Wokwi