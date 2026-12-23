#pragma once
// #include <Arduino.h>
// #include <SPI.h>
// #include <RF24.h>
// #include <Adafruit_GFX.h>
// #include <Adafruit_ST7789.h>
// #include <U8g2_for_Adafruit_GFX.h>
#include "pin_config.h"
// #include "Vibrator_display.h"

// структура приема сообщения
struct sendingMessage
{
  float DVS_t;
  float HYDR_t;
  float TFT_t;
  float CLAMP_PRESS_p;
  float fulTank_V;
  float hydraulic_V;
};
extern sendingMessage rx;
// инициализация
void radio_init();

//TX (Transmit) — линия передачи (устройство «говорит»).
//RX (Receive) — линия приёма (устройство «слушает»).

//прием
void RX_line();

// Отправка массива
void TX_messeng(const pin_config& p);
void TX_test();