#include <Arduino.h>
#include <nvs_flash.h>
#include "app/app.h"

App* app = nullptr;

void setup()
{
#ifndef E32R28T
  Serial.begin(115200);
#endif
  pinMode(TFT_CS, OUTPUT);
  pinMode(SD_CS_PIN, OUTPUT);
#ifndef E32R28T
  pinMode(CH376_CS_PIN, OUTPUT);
  pinMode(TOUCH_CS, OUTPUT);
#endif
  digitalWrite(TFT_CS, HIGH);
  digitalWrite(SD_CS_PIN, HIGH);
#ifndef E32R28T
  digitalWrite(CH376_CS_PIN, HIGH);
  digitalWrite(TOUCH_CS, HIGH);
#endif
  app = new App();

  app->begin();
}

void loop()
{
  app->update();
}