# Smart Helmet Safety System

A prototype-based smart helmet and bike safety system built around two ESP32 boards. The helmet unit checks whether the helmet is worn and whether alcohol or smoke is detected, then shares the status with the bike unit over ESP-NOW. The bike unit controls ignition, monitors impact, and can send emergency SMS alerts with GPS location.

## Project Overview

The system is divided into two parts:

1. Helmet ESP32
   - Detects whether the helmet is worn using a push switch.
   - Reads the MQ sensor for alcohol or smoke detection.
   - Sends `ALLOW` or `BLOCK` status to the bike ESP32.

2. Bike ESP32
   - Receives helmet safety status.
   - Controls the ignition relay.
   - Monitors MPU6050 for impact detection.
   - Reads GPS coordinates.
   - Sends emergency SMS alerts using SIM900A.
   - Displays status on an I2C LCD.

## Architecture

### Communication Flow

```text
Helmet Switch + MQ Sensor
		|
		v
Helmet ESP32
		|
		| ESP-NOW
		v
Bike ESP32
   |      |       |
   |      |       +--> LCD status display
   |      +----------> SIM900A emergency SMS
   +------------------> Relay ignition control
```

### Helmet ESP32 Logic

```text
Switch pressed AND MQ value below threshold
	-> Helmet SAFE
	-> Send ALLOW

Otherwise
	-> Send BLOCK
```

### Bike ESP32 Logic

```text
Receive helmet status
	-> Helmet OK  -> Relay ON
	-> Not OK     -> Relay OFF

Monitor MPU6050
	-> If impact threshold is crossed
	-> Read GPS
	-> Send SMS alert
	-> Show alert on LCD
```

## Hardware Used

### Helmet Unit

- ESP32
- Push switch for helmet-worn detection
- MQ sensor for alcohol or smoke detection
- Battery supply

### Bike Unit

- ESP32
- Relay module for ignition control
- SIM900A GSM module
- GPS module
- MPU6050 gyroscope and accelerometer
- I2C LCD display

## Pin Connections

### Helmet ESP32

- Switch input: GPIO 15
- MQ sensor analog input: GPIO 34

### Bike ESP32

- Relay IN: GPIO 23
- SIM900A TX: GPIO 16
- SIM900A RX: GPIO 17
- GPS TX: GPIO 4
- GPS RX: GPIO 2
- MPU6050 SDA: GPIO 21
- MPU6050 SCL: GPIO 22
- LCD SDA: GPIO 21
- LCD SCL: GPIO 22

## Firmware Files

- [sender.ino](sender.ino) - Helmet-side transmitter code
- [receiver.ino](receiver.ino) - Bike-side receiver and safety controller code

## How It Works

### 1. Helmet Status Check

The helmet ESP32 reads:

- the push switch to verify the helmet is worn
- the MQ sensor to detect alcohol or smoke

If the helmet is worn and the MQ reading stays below the threshold, the device sends an `ALLOW` message. Otherwise, it sends `BLOCK`.

### 2. Ignition Control

The bike ESP32 receives the helmet status through ESP-NOW. If the helmet is safe, the relay is enabled and the bike can start. If not, the relay remains off.

### 3. Accident Detection

The MPU6050 is continuously monitored for impact. When the impact threshold is crossed, the system reads GPS coordinates and sends an emergency SMS through SIM900A. The LCD also displays an alert message.

## Code Summary

### sender.ino

This firmware:

- reads the switch and MQ sensor
- builds a small data packet
- sends helmet safety status using ESP-NOW
- prints `ALLOW` or `BLOCK` to Serial Monitor

### receiver.ino

This firmware:

- receives helmet data using ESP-NOW
- enables or disables the relay based on safety status
- reads GPS data continuously
- checks MPU6050 impact values
- sends SMS alerts when an accident is detected
- updates the LCD with system status

## Recommended Improvements

- Add a cancel button with a 10 to 15 second delay before sending the accident SMS.
- Add heartbeat monitoring so ignition turns off if the helmet unit disconnects.
- Store emergency contact numbers in EEPROM or NVS.
- Add battery protection and proper charging circuitry.
- Tune the MQ threshold and impact threshold after real testing.

## Project Image
![Project Image](./projectImage.jpeg)

## Getting Started

1. Open `sender.ino` in the Arduino IDE or PlatformIO and upload it to the helmet ESP32.
2. Replace the placeholder MAC address in `sender.ino` with the actual bike ESP32 MAC address.
3. Open `receiver.ino` and upload it to the bike ESP32.
4. Connect the modules according to the pin mapping above.
5. Test each module step by step before using the full system.

## Notes

- The MQ threshold may need calibration depending on the sensor model and environment.
- The impact threshold in the firmware is a starting value and should be tuned carefully.
- ESP-NOW devices should be configured on the same Wi-Fi channel for reliable communication.
- Test relay logic, SMS delivery, and GPS locking separately before integrating the whole system.
