// Copyright (c) 2026 Oleg Kalachev <okalachev@gmail.com>
// Repository: https://github.com/okalachev/flix

// Board config and parameter defaults

#pragma once

// Uncomment to build for certain target in Arduino IDE:
// #define FLIX2
// #define AXEL

#ifndef VERSION
#define VERSION "unknown"
#endif

#ifndef LED_BUILTIN
#define LED_BUILTIN 2 // use most common LED pin for ESP32 boards
#endif

#ifdef FLIX2
#define RGB_BUILTIN 21 + SOC_GPIO_PIN_COUNT
#ifndef CONFIG_IDF_TARGET_ESP32S3
#error "Set Tools -> Board to ESP32S3 Dev Module for Flix2 board"
#endif
#ifndef CONFIG_SPIRAM_MODE_OCT
#error "Set Tools -> PSRAM to OPI for Flix2 board"
#endif
#endif

#if CONFIG_IDF_TARGET_ESP32S3 && !defined(ARDUINO_USB_CDC_ON_BOOT)
#error "Set Tools -> USB CDC on Boot to Enabled"
#endif

#include "filter.h"
#include "vector.h"

// Declare configuration variables
extern int imuModel, imuIntPin, imuSckPin, imuMisoPin, imuMosiPin, imuCsPin;
extern int ledType, ledPin, ledCount, standbyEffect;
extern Vector imuRotation;
extern int motorPins[4];
extern int pwmFrequency, pwmResolution, pwmStop, pwmMin, pwmMax;
extern int rollChannel, pitchChannel, throttleChannel, yawChannel, armedChannel, modeChannel;
extern int channelZero[16], channelMax[16];
extern int rcRxPin, voltagePin;
extern int wifiMode, wifiLongRange, wifiBroadcast, udpLocalPort, udpRemotePort, espnowChannel;
extern float rcLossTimeout, descendTime, disarmTilt, voltageScale, voltageLow, ledBrightnessArmed;
extern LowPassFilter<float> voltageFilter;
extern const int MOT_RL, MOT_RR, MOT_FR, MOT_FL, W_AP, W_STA, W_ESPNOW;
extern const int FILL, BLINK, RAINBOW, EFFECT_AXEL;

void setupConfig() {
	#if defined(CONFIG_IDF_TARGET_ESP32S3) || defined(CONFIG_IDF_TARGET_ESP32C3)
		pwmFrequency = 38000;
	#endif

	#ifdef CONFIG_IDF_TARGET_ESP32
		// classic esp32 configuration
		motorPins[MOT_RL] = 12;
		motorPins[MOT_RR] = 13;
		motorPins[MOT_FR] = 14;
		motorPins[MOT_FL] = 15;
	#endif

	#ifdef CONFIG_IDF_TARGET_ESP32C3
		// Abtahi's mini drone: XIAO ESP32C3 + MPU-6500 over SPI
		imuModel = 1; // MPU-6500
		imuSckPin = 6;   // D4, gyro SCL
		imuMosiPin = 7;  // D5, gyro SDA
		imuMisoPin = 20; // D7, gyro AD0
		imuCsPin = 21;   // D6, gyro NCS
		imuRotation = Vector(0, 0, -PI / 2); // gyro X (mounting holes) points right, Y points to the USB end
		// The motors ended up on mirrored corners, so left and right are swapped here
		motorPins[MOT_FL] = 3;  // D1, white/black, counterclockwise
		motorPins[MOT_FR] = 4;  // D2, red/black, clockwise
		motorPins[MOT_RL] = 5;  // D3, red/black, clockwise
		motorPins[MOT_RR] = 10; // D10, white/black, counterclockwise
	#endif

	#ifdef RGB_BUILTIN
		// all boards with built-in RGB LED
		ledType = 1; // WS2812
		ledPin = RGB_BUILTIN - SOC_GPIO_PIN_COUNT;
	#endif

	#ifdef FLIX2
		imuModel = 4; // ICM-40609-D
		imuIntPin = 10;
		imuCsPin = 14;
		imuRotation = Vector(0, 0, -PI / 2);
		voltagePin = 3;
		motorPins[MOT_RL] = 18;
		motorPins[MOT_RR] = 38;
		motorPins[MOT_FR] = 41;
		motorPins[MOT_FL] = 7;
	#endif

	#ifdef AXEL
		imuModel = 1; // MPU-6500
		imuRotation = Vector(0, 0, 0);
		imuSckPin = 1, imuMisoPin = 3, imuMosiPin = 2, imuCsPin = 4;
		motorPins[MOT_RL] = 10;
		motorPins[MOT_RR] = 11;
		motorPins[MOT_FR] = 12;
		motorPins[MOT_FL] = 13;
		voltagePin = 5;
		ledType = 1; // WS2812
		ledPin = 6;
		ledCount = 68;
		ledBrightnessArmed = 0.3;
		standbyEffect = EFFECT_AXEL;
	#endif
}
