#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <U8g2_for_Adafruit_GFX.h>
#include "pin_config.h"
#include "Vibrator_display.h"
#include "Radio.h"
#include <Bounce2.h>

Bounce2::Button buttons[BTN_COUNT];
//Переменная для оборотов двигателя
uint16_t DVS_RPM = 700;
 //инициализация кнопок  
 //флаг нажатие кнопки
 bool flagButton = false;
void init_BUT(){
  pinMode(PIN_VIBR, INPUT_ANALOG);
  for(uint8_t i = 0; i < BTN_COUNT; i++){
  buttons[i].attach(BTN_PINS[i], INPUT_PULLUP);
  buttons[i].interval(10);
  buttons[i].setPressedState(LOW);
  }
}

//проход по кнопкам для проверки нажатия
  bool up_BUT(){
  bool pressed = false;
  for (uint8_t i = 0; i < BTN_COUNT; i++) {
    buttons[i].update();
    if (buttons[i].fell()) {
      pressed = true;       // запоминаем, но цикл не прерываем
    }
  }
  return pressed;
}
//ON/OFF POW
bool BUT_PRESSED(){
  static bool flag = false;
  if (buttons[ON_OFF].pressed()) {
    flag = !flag;
  }  
  return flag;
}
//Зажим разжим
void unclamp_CLAMP(){
//Разжать
  if(buttons[CLAMP].pressed()){
    //clear();
    unclamp(ST77XX_GREEN, 20);
  }
  //Зажать
  if(buttons[but_unclamp].pressed()){
     //clear();
     clamp(ST77XX_GREEN, 50);
  }
}
//Обороты мотора
uint16_t MOTOR_RPM_BUT(){
  
if(buttons[DVS_PLUS].isPressed()){
  DVS_RPM += 10;

    if(DVS_RPM > 2000){
      DVS_RPM = 2000;
    }
  }
  if(buttons[DVS_MINUS].isPressed()){
    DVS_RPM = DVS_RPM - 10;

    if(DVS_RPM < 600){
      DVS_RPM = 600;
  } 
  }
  return DVS_RPM;
}

bool VIBR_ON_OFF(){
  static bool flag = false;
  if (buttons[VIBR_ON].pressed()) {
    flag = !flag;
  }  
  return flag;
}

uint16_t PIN_VIBR_COUNT(){ 
  static uint32_t ema = 0;
  static unsigned long tim = 0;
  static bool first = true;

  if (millis() - tim >= 50) {
    tim = millis();
    uint16_t raw = analogRead(PIN_VIBR);
    if (first) {
      ema = raw;
      first = false;
    } else {
      ema = ema + ((int32_t)raw - (int32_t)ema) / 4;
    }
  }

  return map((uint16_t)ema, 0, 1023, 0, 410);
}
