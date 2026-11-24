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
Bounce2::Button buttons[BTN_COUNT];
//Переменная для оборотов двигателя
uint16_t DVS_RPM = 700;

void setup() {
  //инициализация дисплея
  display_init();
  //инициализация радио
  radio_init();
  //инициализация кнопок  
  for(uint8_t i = 0; i < BTN_COUNT; i++){
  buttons[i].attach(BTN_PINS[i], INPUT_PULLUP);
  buttons[i].interval(10);
  buttons[i].setPressedState(LOW);
  }
  //приветсвие
  drawText(30, 100, "LLC NOVOROSTEKHFLOAT", ST77XX_WHITE);
  delay(2000);
  clear_text(30, 100, "LLC NOVOROSTEKHFLOAT");
}

void loop() {
  for(int i = 0; i < BTN_COUNT; i++){
    buttons[i].update();
  }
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
   //МОТОР, Т мотор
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
   MOTOR(DVS_RPM, ST77XX_GREEN, 50, ST77XX_GREEN);
  //ГИДРАВЛИКА
  HYDRAULICS(50, ST77XX_GREEN, 20, ST77XX_GREEN);

  //ТОПЛИВА ТРАНСМИСИЯ
  onboard_monitor(50, ST77XX_GREEN, 20, ST77XX_GREEN);
}
