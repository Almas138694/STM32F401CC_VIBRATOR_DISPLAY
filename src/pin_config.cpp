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
  buttons[i].interval(20);
  buttons[i].setPressedState(LOW);
  }
}

//проход по кнопкам для проверки нажатия
  void up_BUT(){
  bool pressed = false;
  for (uint8_t i = 0; i < BTN_COUNT; i++) {
    buttons[i].update();
  }
}
//ON/OFF POW
void BUT_POW(){
  static bool onse = false;
  if(!onse){
    POW_Show(onse);
    r.powerOn = onse;
    onse = true;
  }
  static bool flag = false;
  if (buttons[ON_OFF].fell()) {
    flag = !flag;
    POW_Show(flag);
    r.powerOn = flag;
  }  
}
//Стартер
void starter()
{
  static bool flag = false;
   static bool onse = false;
  if(!onse){
     STARTER_show(onse);
     r.starter = onse;
    onse = true;
  }
  if(buttons[STARTER].isPressed()){
     flag = true;
     STARTER_show(flag);
     r.starter = flag;
  }
  else {
    flag = false;
     STARTER_show(flag);
      r.starter = flag;
  }
}
// Зажим разжим
void unclamp_CLAMP(){
  static bool onse = false;
  if(!onse){
    unclamp(ST77XX_GREEN, 20);
    clamp(ST77XX_GREEN, 50);
    r.clampState = 0;
    onse = true;
  }
//Разжать
  if(buttons[CLAMP].fell()){
    //clear();
    unclamp(ST77XX_GREEN, 20);
    r.clampState = 1;
  }
  //Зажать
  if(buttons[but_unclamp].fell()){
     //clear();
     clamp(ST77XX_GREEN, 50);
     r.clampState = 2;
  }

}
//Обороты мотора
void MOTOR_RPM_BUT(){
  static unsigned long tim_but = 0;
   static unsigned long tim_but_spid = 0;
   static bool onse = false;
   uint8_t button_state = buttons[DVS_PLUS].read();
  if(!onse){
    MOTOR(DVS_RPM, ST77XX_WHITE);
    r.rpm = 0;
    onse = true;
  }

  if(millis() - tim_but > 500 && buttons[DVS_PLUS].isPressed()){
    DVS_RPM += 10;
    
    if(millis() - tim_but_spid > 1000){
        DVS_RPM += 10;
    }
    if(DVS_RPM > 2000){
      DVS_RPM = 2000;
    }
     MOTOR(DVS_RPM, ST77XX_WHITE);
      tim_but = millis();
  }
  if(button_state){
    tim_but_spid = millis();
  }
  if(buttons[DVS_MINUS].isPressed()){
    DVS_RPM = DVS_RPM - 10;

    if(DVS_RPM < 600){
      DVS_RPM = 600;
    } 
     MOTOR(DVS_RPM, ST77XX_WHITE);
  }
  r.rpm = DVS_RPM;
}
 //вкл выкл вибр
void VIBR_ON_OFF(){
  static bool onse = false;
  if(!onse){
    state_Vibr(onse);
    onse = true;
  }
  static bool flag = false;
  if (buttons[VIBR_ON].fell()) {
    flag = !flag;
    state_Vibr(flag);
  }
  r.vibrOn = flag;   
}
// АМПЛИТУДА
void AMPL(){
  static int8_t gap = 0;
  static bool onse = false;
  uint16_t color = ST77XX_GREEN;
  if(!onse){
    AMP_Show(0, color);
    onse = true;
  }
  if(buttons[AMPL_PLUS].fell()){
    gap++;
    if(gap > 20){
      gap = 20;
    }
    AMP_Show(gap, color);
  }
  if(buttons[AMPL_MINUS].fell()){
    gap--;
    if(gap < 0){
      gap = 0;
    }
    AMP_Show(gap, color);
  }
  r.amplitude = gap;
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

