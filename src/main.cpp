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
bool chow = false;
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
  
  //Обход кнопок
  up_BUT();
  
  //POW
  BUT_PRESSED();
  
 // Зажать разжать
  unclamp_CLAMP();
  //ВИБРАЦИЯ
  VIBR();
  //обороты мотора
  MOTOR(MOTOR_RPM_BUT(), ST77XX_GREEN, 50, ST77XX_GREEN);
//обновление ин
 if((millis() - tim) > 1000){
  tim = millis();
  show_display();
 }
}
