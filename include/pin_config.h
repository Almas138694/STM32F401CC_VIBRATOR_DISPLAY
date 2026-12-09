#pragma once
#include <Arduino.h>
#include <stdint.h>

//структура для передачи
// struct Radio
// {
//   uint8_t seq;         // счётчик пакетов (для контроля доставки)
//   uint8_t powerOn;     // 0/1 — питание
//   uint8_t starter;     // 0/1 — стартер
//   uint8_t clampState;  // 0 = выкл, 1 = разжать 2 = зажат
//   uint8_t vibrOn;      // 0/1 — вибратор
//   uint8_t amplitude;   // 0..20
//   uint16_t rpm;        // 600..2000
//   uint16_t pinVibr;    // значение PIN_VIBR_COUNT()
//   uint8_t crc;         // простая контрольная сумма
// };
// extern Radio r;

//Дисплей
constexpr uint8_t TFT_CS  =  PA4;
constexpr uint8_t TFT_DC  =  PA3;
constexpr uint8_t TFT_RST =  PA2;

//РАДИО
constexpr uint8_t nRF_MOSI = PB15;
constexpr uint8_t nRF_MISO = PB14;
constexpr uint8_t nRF_SCK =  PB13;
constexpr uint8_t RF_CE  =   PB5;
constexpr uint8_t RF_CSN  =  PB12;
// присвоение цифр для названий
enum PIN_INDX : uint8_t {
  DVS_PLUS,
  DVS_MINUS,
  ON_OFF,
  STARTER,
  but_unclamp,
  CLAMP,
  VIBR_ON,
  AMPL_PLUS,
  AMPL_MINUS,
  BTN_COUNT  //конечное число
};
//МОТОР ОБОРОТЫ
constexpr uint8_t PIN_DVS_PLUS = PB7;
constexpr uint8_t PIN_DVS_MINUS = PB6;

//ВКЛ/ВЫКЛ
constexpr uint8_t PIN_ON_OFF = PA8;

//СТАРТ
constexpr uint8_t PIN_STARTER = PA15;

//РАЗЖИМ
constexpr uint8_t PIN_unclamp = PB8;

//ЗАЖИМ
constexpr uint8_t PIN_CLAMP = PB4;

//ВКЛ ВИБР
constexpr uint8_t PIN_VIBR_ON = PB9;

//Амплитуда в мм
constexpr uint8_t PIN_AMPL_PLUS = PA1;
constexpr uint8_t PIN_AMPL_MINUS = PB0;

//АНАЛОГ АМПЛИТУДА
constexpr uint8_t PIN_VIBR = PA0;

//массив для пинов
constexpr uint8_t BTN_PINS[BTN_COUNT] = {
    PIN_DVS_PLUS,
    PIN_DVS_MINUS,
    PIN_ON_OFF,
    PIN_STARTER, 
    PIN_unclamp,
    PIN_CLAMP,
    PIN_VIBR_ON,
    PIN_AMPL_PLUS,
    PIN_AMPL_MINUS
};
// инициализация кнопок
void init_BUT();
//Обход кнопок
void up_BUT();
//POWER
void BUT_POW();
//STARTER
void starter();
//Зажать разжать
void unclamp_CLAMP();
//обороты мотора
void MOTOR_RPM_BUT();
//вкл выкл амплитуда
void VIBR_ON_OFF();
//Амплетуда
void AMPL();
//Потенциометр
uint16_t PIN_VIBR_COUNT();