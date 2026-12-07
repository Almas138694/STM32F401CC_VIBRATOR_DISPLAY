#pragma once
#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <U8g2_for_Adafruit_GFX.h>
#include "pin_config.h"
#include "Vibrator_display.h"
// инициализация
void radio_init();
//структура для передачи
struct Radio
{
  uint8_t seq;         // счётчик пакетов (для контроля доставки)
  uint8_t powerOn;     // 0/1 — питание
  uint8_t starter;     // 0/1 — стартер
  uint8_t clampState;  // 0 = выкл, 1 = разжать 2 = зажат
  uint8_t vibrOn;      // 0/1 — вибратор
  uint8_t amplitude;   // 0..20
  uint16_t rpm;        // 600..2000
  uint16_t pinVibr;    // значение PIN_VIBR_COUNT()
  uint8_t crc;         // простая контрольная сумма
};
Radio r;
//TX (Transmit) — линия передачи (устройство «говорит»).
//RX (Receive) — линия приёма (устройство «слушает»).

//прием
void RX_line();
//передача
uint8_t TX_line();