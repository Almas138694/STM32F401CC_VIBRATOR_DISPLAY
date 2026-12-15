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

//TX (Transmit) — линия передачи (устройство «говорит»).
//RX (Receive) — линия приёма (устройство «слушает»).

//прием
void RX_line();
// //передача
// bool TX_struct(Radio& p);
// // контрольная сумма
// uint8_t calc_crc(const Radio& p);
// Отправка массива
void TX_messeng(const pin_config& p);
void TX_test();