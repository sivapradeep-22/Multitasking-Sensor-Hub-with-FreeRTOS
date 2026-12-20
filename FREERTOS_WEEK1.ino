#include <Arduino.h>
#include <Wire.h>
#include <esp_timer.h>

// PIN CONFIGURATION
#define SDA_PIN 21
#define SCL_PIN 22
#define LED_PIN 2
#define MPU_ADDR 0x68
// TASK PERIODS
#define SENSOR_PERIOD 500
#define LED_PERIOD 500
#define SERIAL_PERIOD 2000
// SENSOR DATA STRUCTURE
struct SensorData {
  float x;
  float y;
  float z;
  float period;
};
QueueHandle_t sensorQueue;
QueueHandle_t ledQueue;

void writeRegister(byte reg, byte value) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

bool readAccelerometer(float &x, float &y, float &z) {

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);

  if (Wire.endTransmission(false) != 0)
    return false;

  if (Wire.requestFrom(MPU_ADDR, 6) != 6)
    return false;

  int16_t rawX = (int16_t)((Wire.read() << 8) | Wire.read());
  int16_t rawY = (int16_t)((Wire.read() << 8) | Wire.read());
  int16_t rawZ = (int16_t)((Wire.read() << 8) | Wire.read());

  x = (rawX / 16384.0) * 9.80665;
  y = (rawY / 16384.0) * 9.80665;
  z = (rawZ / 16384.0) * 9.80665;

  return true;
}


void SensorTask(void *parameter) {

  TickType_t lastWakeTime = xTaskGetTickCount();

  int64_t previousTime = 0;

  while (1) {

    int64_t currentTime = esp_timer_get_time();

    SensorData data;

    if (previousTime != 0) {
      data.period = (currentTime - previousTime) / 1000.0;
    } else {
      data.period = 0;
    }

    previousTime = currentTime;

    if (readAccelerometer(data.x, data.y, data.z)) {
      xQueueOverwrite(sensorQueue, &data);
    }

    vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(SENSOR_PERIOD));
  }
}

void LEDTask(void *parameter) {

  TickType_t lastWakeTime = xTaskGetTickCount();

  int64_t previousTime = 0;

  bool ledState = false;

  while (1) {

    int64_t currentTime = esp_timer_get_time();

    float actualPeriod = 0;

    if (previousTime != 0) {
      actualPeriod = (currentTime - previousTime) / 1000.0;
      xQueueOverwrite(ledQueue, &actualPeriod);
    }

    previousTime = currentTime;

    ledState = !ledState;

    digitalWrite(LED_PIN, ledState);

    vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(LED_PERIOD));
  }
}


void SerialTask(void *parameter) {

  TickType_t lastWakeTime = xTaskGetTickCount();

  int64_t previousTime = 0;

  SensorData receivedData;
  float ledActualPeriod = 0;

  while (1) {

    int64_t currentTime = esp_timer_get_time();

    float serialActualPeriod = 0;

    if (previousTime != 0) {
      serialActualPeriod = (currentTime - previousTime) / 1000.0;
    }

    previousTime = currentTime;

    if (xQueuePeek(sensorQueue, &receivedData, 0) == pdTRUE) {

      xQueuePeek(ledQueue, &ledActualPeriod, 0);

      Serial.println("\n========== FREERTOS REPORT ==========");

      Serial.print("Acceleration X: ");
      Serial.println(receivedData.x);

      Serial.print("Acceleration Y: ");
      Serial.println(receivedData.y);

      Serial.print("Acceleration Z: ");
      Serial.println(receivedData.z);

      Serial.print("Sensor Task Period: ");
      Serial.print(receivedData.period);
      Serial.println(" ms");

      Serial.print("LED Task Period: ");
      Serial.print(ledActualPeriod);
      Serial.println(" ms");

      Serial.print("Serial Task Period: ");
      Serial.print(serialActualPeriod);
      Serial.println(" ms");

      Serial.println("=====================================");
    }

    vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(SERIAL_PERIOD));
  }
}


// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);

  pinMode(LED_PIN, OUTPUT);

  // Wake up MPU6050
  writeRegister(0x6B, 0x00);

  // Configure accelerometer to +/- 2g
  writeRegister(0x1C, 0x00);

  delay(100);

  Serial.println("\nESP32 FREERTOS WEEK 1");

    sensorQueue = xQueueCreate(1, sizeof(SensorData));
  ledQueue = xQueueCreate(1, sizeof(float));

  if (sensorQueue == NULL || ledQueue == NULL) {
    Serial.println("Queue creation failed!");
    while (1) {
      delay(1000);
    }
  }

  BaseType_t sensorStatus = xTaskCreate(
    SensorTask, "Sensor Task", 4096, NULL, 3, NULL
  );

  BaseType_t ledStatus = xTaskCreate(
    LEDTask, "LED Task", 2048, NULL, 2, NULL
  );

  BaseType_t serialStatus = xTaskCreate(
    SerialTask, "Serial Task", 4096, NULL, 1, NULL
  );

  if (sensorStatus != pdPASS ||
      ledStatus != pdPASS ||
      serialStatus != pdPASS) {

    Serial.println("Task creation failed!");
  }
}

void loop() {
  vTaskDelay(portMAX_DELAY);
}