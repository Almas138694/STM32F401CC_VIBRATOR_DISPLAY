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
  unclamp_CLAMP();
  MOTOR_RPM_BUT();
  MOTOR_RPM_BUT();
  VIBR_ON_OFF();
  VIBR();
  AMPL();
  TX_messeng();
  if(millis() - tim >= 1000){
    show_display();
  }
}
