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
void DEL(uint16_t x, uint8_t y);
//Стрелка в право
void arrowRight(int x, int y, int len, uint16_t color);
//Стрелка в лево
void arrowLeft(int x, int y, int len, uint16_t color);
//ввывод текста по координатам
void drawText(int x, int y, const char* text, uint16_t color);
//вкл 
void POW_Show(bool flag);
//Стартер
void STARTER_show(bool flag);
////<--|--> Розжим
void unclench(uint16_t color, long Bar);

//-->|<-- Зажим
void clamp(uint16_t color, long Bar);
//--------------------------------------------------------------
//=============== Показ амплитуды  ========================== //|
void AMP_Show ( /*int8_t AMP_count,*/ uint16_t color_AMP);    //|
//================== Плюс минус ==========================    //|
void drawPlus( int16_t x, int16_t y, uint16_t color);         //|
//минус                                                       //|
void drawMinus(int16_t x, int16_t y, uint16_t color);         //|
//---------------------------------------------------------------
//ДВИГАТЕЛь, ТЕМПЕРАТУРА ДВИГАТЕЛЯ
void MOTOR(uint16_t RPM, uint16_t color_RPM);

//ТОПЛИВА И УРОВЕНЬ ГИДРАВЛИКИ
void HYDRAULICS_FUL_TANK(int Fuel_Tank, uint16_t color_T, int level, uint16_t color_level);

//ТЕМПЕРАТУРА ТРАНСМИССИ И ГИДРАВЛИКИ
void onboard_monitor(int Transmission, uint16_t color_TR,  int HYD_t, uint16_t color_HYD_t, int8_t DVS_t, uint16_t color_DVS_t);
//вкл выкл вибр
void state_Vibr(bool state);
//Вибрация
void VIBR();
//Обновление и показ дисплея
void show_display();
//TX передача вывод сообщения
void TX_mes_inf(uint8_t answer);

//-------------------потеря связи с приемником -----------------------------
void RX_mes_inf(bool reception);
