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
void up_BUT(){
  for(int i = 0; i < BTN_COUNT; i++){
      buttons[i].update();
  }
}
//ON/OFF POW
bool BUT_PRESSED(){
  static bool flag = false;
  if (buttons[ON_OFF].pressed()) {
    flag = !flag;
  }  
  flagButton = false;
  FlagBut(flagButton);
  return flag;
}
//Зажим разжим
void unclamp_CLAMP(){
//Разжать
  flagButton = false;
  FlagBut(flagButton);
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
  flagButton = false;
  FlagBut(flagButton);
  static uint32_t lastRepeat = 0; // отчет от последнего события
  constexpr uint32_t REPEAT_MS = 150;  // время которое должно пройти
if(buttons[DVS_PLUS].pressed()){
  DVS_RPM += 10;

    if(DVS_RPM > 2000){
      DVS_RPM = 2000;
    }
  lastRepeat = millis();
} else if(buttons[DVS_PLUS].isPressed() && millis() - lastRepeat > REPEAT_MS){ 
    DVS_RPM += 10;

    if(DVS_RPM > 2000){
      DVS_RPM = 2000;
    }
    lastRepeat = millis();
  }
  if(buttons[DVS_MINUS].pressed()){
    DVS_RPM = DVS_RPM - 10;

    if(DVS_RPM < 600){
      DVS_RPM = 600;
  } 
  lastRepeat = millis();
  }else if(buttons[DVS_MINUS].isPressed() && millis() - lastRepeat > REPEAT_MS){
     DVS_RPM = DVS_RPM - 10;

    if(DVS_RPM < 600){
      DVS_RPM = 600;
    }
    lastRepeat = millis();
  }

  return DVS_RPM;
}

uint8_t AMPL_ON_OFF(){
  flagButton = false;
  FlagBut(flagButton);
  static bool ON_OFF = false;
  if(buttons[VIBR_ON].pressed()){
    ON_OFF = !ON_OFF;
  }
  return ON_OFF;
}

uint16_t PIN_VIBR_COUNT(){
  flagButton = false;
  FlagBut(flagButton);
  return map(analogRead(PIN_VIBR), 0, 1023, 0, 410); 
}

bool FlagBut(bool flag_but)
{
  bool flagShoy = flag_but;
    return flagShoy;
}
