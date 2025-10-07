#include <Arduino.h>

// Use only core 1 for demo purposes (core 0 if UNICORE build)
#if CONFIG_FREERTOS_UNICORE
static const BaseType_t app_cpu = 0;
#else
static const BaseType_t app_cpu = 1;
#endif


static const uint8_t LED_PIN = 13;                 // change to 2 if using onboard LED
static const TickType_t BLINK_MS = pdMS_TO_TICKS(500);

void toggleLED(void *parameter) {
  (void)parameter;
  Serial.printf("toggleLED running on core %d\n", xPortGetCoreID());
  for (;;) {
    digitalWrite(LED_PIN, HIGH);
    vTaskDelay(BLINK_MS);
    digitalWrite(LED_PIN, LOW);
    vTaskDelay(BLINK_MS);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  // Task to run forever, pinned to selected core
  xTaskCreatePinnedToCore(
      toggleLED,        // Task function
      "Toggle LED",     // Name (for debugging)
      1024,             // Stack size in *words* (1024 words ≈ 4 KB)
      NULL,             // Task parameter
      1,                // Priority
      NULL,             // Task handle (unused)
      app_cpu           // Core to run the task on
  );
}

void loop() {
  // put your main code here, to run repeatedly:

}
