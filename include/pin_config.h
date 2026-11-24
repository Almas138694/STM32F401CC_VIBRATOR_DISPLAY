#pragma once
#include <Arduino.h>
#include <stdint.h>

//Дисплей
#define TFT_CS    PA4
#define TFT_DC    PA3
#define TFT_RST   PA2

//РАДИО
#define nRF_MOSI  PB15
#define nRF_MISO  PB14
#define nRF_SCK   PB13
#define RF_CE     PB5
#define RF_CSN    PB12
// присвоение цифр для названий
enum PIN_INDX : uint8_t {
  DVS_PLUS,
  DVS_MINUS,
  ON_OFF,
  STERTER,
  CLAMPING,
  CLAMP,
  VIBR_ON,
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
constexpr uint8_t PIN_CLAMPING = PB8;

//ЗАЖИМ
constexpr uint8_t PIN_CLAMP = PB4;

//ВКЛ ВИБР
constexpr uint8_t PIN_VIBR_ON = PB9;

//АНАЛОГ АМПЛИТУДА
constexpr uint8_t PIN_AMPL = PA0;

//массив для пинов
constexpr uint8_t BTN_PINS[BTN_COUNT] = {
    PIN_DVS_PLUS,
    PIN_DVS_MINUS,
    PIN_ON_OFF,
    PIN_STARTER, 
    PIN_CLAMPING,
    PIN_CLAMP,
    PIN_VIBR_ON
};
// инициализация кнопок
void init_BUT();
//Обход кнопок
void up_BUT();
//Зажать разжать
void CLAMPING_CLAMP();
//обороты мотора
uint16_t MOTOR_RPM_BUT();