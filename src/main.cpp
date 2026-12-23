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
// STM32 core: SPIClass(mosi, miso, sclk)
// SPI2 на Black Pill: MOSI=PB15, MISO=PB14, SCK=PB13
uint16_t amp = 0;
bool show_disp = true;
unsigned long tim = 0;
unsigned long tim_mes = 0;
pin_config p = {};

void setup() {
   
  //инициализация дисплея
  display_init();
  //инициализация радио
  radio_init();
  //инициализация кнопок  
  init_BUT();
  //приветсвие
  drawText(30, 100, "LLC NOVOROSTEKHFLOAT", ST77XX_WHITE);
  delay(2000);
  clear_text(30, 100, "LLC NOVOROSTEKHFLOAT");
}

void loop() {  
     up_BUT();
     BUT_POW();
     starter();
     unclench_CLAMP();
     MOTOR_RPM_BUT();
     VIBR_ON_OFF();
     VIBR();
     AMPL();
     //прием сообщения
     RX_line();
     //Отправка сообщения
     if(millis()-tim_mes >= 600){
     TX_messeng(p);
     tim_mes = millis();
  }
    
  if(millis() - tim >= 200){
    //TX_test();
    show_display();
    tim = millis();
  }
}
