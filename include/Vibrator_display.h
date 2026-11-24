#pragma.once
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <U8g2_for_Adafruit_GFX.h>
#include "pin_config.h"
#include <SPI.h>
#include <RF24.h>
// загрузка и настройка дисплея
void display_init();
// стирания по координатам х, у (х - горизонталь, у - вертикаль)
void clear_text(int x, int y, const char* text);
// очистка 
void clear();
//очистка по координатам
void DEL(uint8_t x, uint8_t y);
//Стрелка в право
void arrowRight(int x, int y, int len, uint16_t color);
//Стрелка в лево
void arrowLeft(int x, int y, int len, uint16_t color);
//ввывод текста по координатам
void drawText(int x, int y, const char* text, uint16_t color);
////<--|--> Розжим
void clamping(uint16_t color, long Bar);

//-->|<-- Зажим
void drawClamp(uint16_t color, long Bar);

//ДВИГАТЕЛь
void MOTOR(uint16_t RPM, uint16_t color_RPM, int8_t DVS_t, uint16_t color_DVS_t);

//ГИДРАВЛИКА
void HYDRAULICS(int level, uint16_t color_level, int HYD_t, uint16_t color_HYD_t);

//ТЕМПЕРАТУРА трансмисии, уровень топлива
void onboard_monitor(int Fuel_Tank, uint16_t color_T, int Transmission, uint16_t color_TR);

//Амплитуда
void AMPLITUDA();