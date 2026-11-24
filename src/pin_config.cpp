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
void init_BUT(){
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
//Зажим разжим
void CLAMPING_CLANP(){
//Разжать
  if(buttons[CLAMP].pressed()){
    //clear();
    clamping(ST77XX_GREEN, 20);
  }
  //Зажать
  if(buttons[CLAMPING].pressed()){
     //clear();
     drawClamp(ST77XX_GREEN, 50);
  }
}
//Обороты мотора
uint16_t MOTOR_RPM_BUT(){
if(buttons[DVS_PLUS].isPressed()){ 
    DVS_RPM = DVS_RPM + 10;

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