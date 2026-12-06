#include <stdint.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define LED_PIN 14
#define ONE_WIRE_BUS 5
#define TEMP_THRESHOLD 25.0

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

QueueHandle_t ledQueue;
QueueHandle_t displayQueue;
TaskHandle_t task1Handle;
TaskHandle_t task2Handle;
TaskHandle_t task3Handle;

void vSensorTask(void *pvParameters) {
  float tempC = 0.0f;
  for (;;) {
    sensors.requestTemperatures();
    float reading = sensors.getTempCByIndex(0);
    if (reading != DEVICE_DISCONNECTED_C) {
      tempC = reading;
      xQueueSend(ledQueue, &tempC, pdMS_TO_TICKS(100));
      xQueueSend(displayQueue, &tempC, pdMS_TO_TICKS(100));
      Serial.print("Temp: ");
      Serial.println(tempC);
    } else {
      Serial.println("DS18B20 sensor is not connected");
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void vLedTask(void *pvParameters) {
  float tempC = 0.0f;
  for (;;) {
    if (xQueueReceive(ledQueue, &tempC, portMAX_DELAY) == pdPASS) {
      if (tempC >= TEMP_THRESHOLD) {
        digitalWrite(LED_PIN, HIGH);
        Serial.println("LED ON");
      } else {
        digitalWrite(LED_PIN, LOW);
        Serial.println("LED OFF");
      }
    }
  }
}

void vDisplayTask(void *pvParameters) {
  float temp = 0.0f;
  for (;;) {
    if (xQueueReceive(displayQueue, &temp, portMAX_DELAY) == pdPASS) {
      display.clearDisplay();
      display.setTextSize(1);
      display.setTextColor(SSD1306_WHITE);
      display.setCursor(0, 0);
      display.print("temp: ");
      display.println(temp, 1);
      display.display();
    }
  }
}

void setup() {
  Wire.begin(21, 22);
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  sensors.begin();
  ledQueue = xQueueCreate(10, sizeof(float));
  displayQueue = xQueueCreate(10, sizeof(float));
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for (;;) {
      vTaskDelay(pdMS_TO_TICKS(1000));
    }
  }
  display.clearDisplay();
  display.display();
  xTaskCreate(vSensorTask, "SensorTask", 4096, NULL, 1, &task1Handle);
  xTaskCreate(vDisplayTask, "DisplayTask", 4096, NULL, 1, &task3Handle);
  xTaskCreate(vLedTask, "LedTask", 4096, NULL, 1, &task2Handle);
}

void loop() {
}
