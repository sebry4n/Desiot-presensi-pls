#include <Arduino.h>
#include "DHTesp.h"
#include <LM35.h>    
#include <Ticker.h>

#ifndef ESP32
#pragma message(THIS EXAMPLE IS FOR ESP32 ONLY!)
#error Select ESP32 board.
#endif

DHTesp dht;
LM35 temp(18);

TaskHandle_t tempTaskHandle = NULL;
Ticker tempTicker;

bool tasksEnabled = false;
int dhtPin = 17;
volatile int tickCounter = 0;

void tempTask(void *pvParameters);
bool getTemperature();
void triggerGetTemp();

bool initTemp() {
  dht.setup(dhtPin, DHTesp::DHT11);
  Serial.println("DHT initiated");

  xTaskCreatePinnedToCore(
      tempTask,
      "tempTask",
      4000,
      NULL,
      5,
      &tempTaskHandle,
      1);

  if (tempTaskHandle == NULL) {
    Serial.println("Failed to start task for temperature update");
    return false;
  } else {
    tempTicker.attach(10, triggerGetTemp);
  }
  return true;
}

void triggerGetTemp() {
  if (tempTaskHandle != NULL) {
    xTaskResumeFromISR(tempTaskHandle);
  }
}

void tempTask(void *pvParameters) {
  while (1) {
    if (tasksEnabled) {
        getTemperature();
    }
    vTaskSuspend(NULL);
  }
}

bool getTemperature() {
  TempAndHumidity newValues = dht.getTempAndHumidity();

  if (dht.getStatus() != 0) {
    Serial.println("ERROR," + String(dht.getStatusString()));
    return false;
  }

  float lm35C = temp.cel() - 145; 

  // CSV: DHT_Temp, DHT_Hum, LM35_Temp
  Serial.print(newValues.temperature, 1);
  Serial.print(",");
  Serial.print(newValues.humidity, 1);
  Serial.print(",");
  Serial.println(lm35C, 1);

  return true;
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  initTemp();
  tasksEnabled = true;

  // Print CSV header
  Serial.println("Sample,DHT_Temp_C,DHT_Humidity,LM35_Temp_C");
}

void loop() {
  delay(100);
}
