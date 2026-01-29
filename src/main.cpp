/*********************************************
 * Id: math1851 (Liam Mathews)
 * Class: CS 452 (Real Time Operating Systems)
 * Date: 4/18/2024
 * Objective: Create an IOT Device using the ESP32 and multiple
 *            peripherals that communicates with the RTOS server.
 * 
 * SECRET_KEY: 2436e8c114aa64ee
 * IOT Device_ID: 1013
 * Target Server: http://ec2-34-215-160-110.us-west-2.compute.amazonaws.com/
 * JSON Formatting: JSONDocument doc;
 * doc["key"] = "value";
 *********************************************/
#include <Arduino.h>
#include "iotHeaders.hpp"

JsonArray returnCommand;

extern iotData *dataController;

void vTestTask(void* pvParameters){
  for(;;){
    printf("Hello from vTestTask\n");
    printf("Testing... %d\n", dataController->getFreqValue(0));
    dataController->setCommands();
    Serial.println("Returned from setCommands\n");
    returnCommand = dataController->getCommands();
    //const char *rotateCW = returnCommand[0];
  for(JsonVariant commands : returnCommand){
    printf("Here is the JSON array: ");
    Serial.println(commands.as<String>());  
    printf("JSON Array is over\n");
    if(commands["command"] == "RotQCW"){
      //printf("########\n");
      controlStepper(0);
    }else if(commands["command"] == "RotQCCW"){
      //printf("RotQCCW &&&&&&&&&&&&&\n");
      controlStepper(1);
    }
  }
    // run through list of actions that have been 
    vTaskDelay(1000);
  }
}

void vReceiveTask(void* pvParameters){
  for(;;){
    printf("Arrived at vReceiveTask\n");
    // query IOT source for commands
    // display current time
    printf("In the for loop\n");
    printf("%d\n", WiFi.status());
    //retrieveDate = strdup(getTime());
    printf("Printing getTime:\n");
    getTime();
    //sendData();
    vTaskDelay(5000);
  }
/*
if(time since checkFreq has passed){
// call function to send query to server, return pointer?
// parse through response
// if 

*/
}

void setup() {
  Serial.begin(MONITOR_SPEED); // initalize Serial output to 115200
  pinMode(LED_PIN, OUTPUT); // initialize target LED
  pinMode(BUTTONPIN1, INPUT);

  startWiFi();
  getAuthCode();

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  /*while not S1 pressed, "sign in and then push button"*/
  while(digitalRead(BUTTONPIN1) != 1){
    printf("Please log in and push S1\n");
    delay(1000);
  }

  // make a task to create/connect to the server
  // stack size 2048 words, priority 2
  printf("Back to setup\n");
  xTaskCreate(vTestTask, "Test", 4096, NULL, 2, NULL);
  xTaskCreate(vReceiveTask, "Receive", 4096, NULL, 2, NULL);
  printf("Made it past xTaskCreate\n");
}

void loop() {}

