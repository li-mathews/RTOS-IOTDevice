#ifndef IOT_HEADERS
#define IOT_HEADERS

// FreeRTOS includes
#include <Arduino.h>
#include <FreeRTOSConfig.h>
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include <stdio.h>

// Wi-Fi includes
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <ESPAsyncWebServer.h>

// time
#include "time.h"

// I2C driver
#include "driver/i2c.h"

// driver for GPS
#include "TinyGPSPlus.h"

#include "string.h"

// add more libraries for each peripheral

//*******************************************************************
#define LED_PIN LED_BUILTIN // set value for ESP32's built-in LED
#define BUTTONPIN1 18

#define IN1 13
#define IN2 12
#define IN3 16
#define IN4 17

static char returnString[50];
static char otherReturnString[50];

void startWiFi();
void getTime();
void getAuthCode();

void controlStepper(int);
void sendData();
//JsonArray queryCommands();


class iotData{
    private:
        float temperature;
        float humidity;
        float lumens;

        int checkFreq;
        int sendFreq;

        JsonArray serverCommands;
    public:
        iotData();
        void setFloatValue(int, float);
        float getFloatValue(int);

        void setFreqValue(int, int);
        int getFreqValue(int);

        void setCommands();
        JsonArray getCommands();
};

#endif