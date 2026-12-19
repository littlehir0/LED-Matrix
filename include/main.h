#ifndef MAIN_H
#define MAIN_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_LIS3DH.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN             2
#define LIS_ADD             0x19
#define MATRIX_WIDTH        4
#define MATRIX_HEIGHT       4

// Calibration
#define NUMBER_OF_SAMPLES   20

// Main
#define NUMBER_OF_PIXELS    16
#define MAX_BRIGTNESS       255



#endif