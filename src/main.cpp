#include <Arduino.h>

#if CONFIG_FREERTOS_UNICORE
  static const BaseType_t app_core = 0;
#else
  static const BaseType_t app_core = 1;
#endif

const int ledPin = 22;

// Task handlers para os processos 
static TaskHandle_t task_1 = NULL;
static TaskHandle_t task_2 = NULL;

static int ledDelay = 500;

void blinkLedTask(void *p);
void receiveInputTask(void *p);

void setup() {
  Serial.begin(115200);

  pinMode(ledPin, OUTPUT);

  xTaskCreatePinnedToCore(
                blinkLedTask,
                "Blink Led",
                1024,
                NULL,
                1,
                &task_1,
                app_core);
///*
  xTaskCreatePinnedToCore(
                receiveInputTask,
                "Receive input",
                4096,
                NULL,
                1,
                &task_2,
                app_core);
//*/
}

void loop() {

}

void blinkLedTask(void *p) {
  while(1) {
    int delay = (ledDelay/portTICK_PERIOD_MS);
    Serial.print(delay);

    digitalWrite(ledPin, HIGH);
    vTaskDelay(delay);
    digitalWrite(ledPin, LOW);
    vTaskDelay(delay);
  }
}


void receiveInputTask(void *p) {
  char buffer[16];
  while(1){
    size_t index = 0;
    Serial.println("Input the amount of delay that you want: ");

    // Lendo caracter a caracter
    while(Serial.available() && index < sizeof(buffer) -1) {
      char c = Serial.read();
      if (c == '\n' || c == '\r') break;
      buffer[index++] = c;
    }
    buffer[index] = '\0'; // String finalizada

    if(index > 0) {
      int value = atoi(buffer);
      ledDelay = value;
    }
    vTaskDelay(200/portTICK_PERIOD_MS);

  }
}