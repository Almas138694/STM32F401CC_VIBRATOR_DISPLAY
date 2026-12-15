#pragma once
#include <Arduino.h>
#include <stdint.h>

struct pin_config
{
  uint8_t power;                //POW
  uint8_t starter;             //STARTER
  uint16_t rpm_dvs;           //RPM +-
  uint8_t clamp_unclench;     //зажать разжать
  uint8_t vibr_pow;         //вкл вибратора
  uint16_t vibr_analog;    // значения аналогового входа
  uint8_t amplituda;      //амплитуда
};
extern pin_config p;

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
  ON_OFF,    //POW
  STARTER,   //STARTER
  DVS_PLUS,  // RPM +
  DVS_MINUS,  //RPM -
  but_unclench,  //РАЗЖАТЬ
  CLAMP,        //ЗАЖАТЬ
  VIBR_ON,      //ВКЛ ВИБР
  AMPL_PLUS,    //АМПЛИТУДА +
  AMPL_MINUS,   //АМПЛИТУДА -
  BTN_COUNT  //конечное число
};

//ВКЛ/ВЫКЛ
constexpr uint8_t PIN_ON_OFF = PA8;

//СТАРТ
constexpr uint8_t PIN_STARTER = PA15;

//МОТОР ОБОРОТЫ
constexpr uint8_t PIN_DVS_PLUS = PB7;
constexpr uint8_t PIN_DVS_MINUS = PB6;

//РАЗЖИМ
constexpr uint8_t PIN_unclench = PB8;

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
    PIN_ON_OFF,
    PIN_STARTER, 
    PIN_DVS_PLUS,
    PIN_DVS_MINUS,
    PIN_unclench,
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
void unclench_CLAMP();
//обороты мотора
void MOTOR_RPM_BUT();
//вкл выкл амплитуда
void VIBR_ON_OFF();
//Амплетуда
void AMPL();
//Потенциометр
uint16_t PIN_VIBR_COUNT();