#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <U8g2_for_Adafruit_GFX.h>
#include "pin_config.h"
#include "Vibrator_display.h"
#include <SPI.h>
#include <RF24.h>

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
U8G2_FOR_ADAFRUIT_GFX u8g2;   // "надстройка" с кириллическими шрифтами

//Настройки дисплея
void display_init(){
  Serial.begin(115200);
  tft.init(240, 320);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);

  u8g2.begin(tft);
  u8g2.setFont(u8g2_font_9x15_t_cyrillic);
  u8g2.setFontMode(1);
}

// //для стирания по месту по координатам
//              // |КООРдинаты|длинна, ШИРИНА
//     tft.fillRect(x = 80, y = 60-20, 70, 20, ST77XX_BLACK);
void DEL(uint8_t x, uint8_t y){
   tft.fillRect(x, y-20, 70, 20, ST77XX_BLACK);
}
void clear(){
   tft.fillScreen(ST77XX_BLACK);
}
//очистка текста
void clear_text(int x, int y, const char* text){
  u8g2.setFont(u8g2_font_10x20_mf);
 // х горизонталь, у вертикаль, 70*20 размер 70 ширина пикселя 20 высота
 uint16_t w = u8g2.getUTF8Width(text);
  tft.fillRect(x, y-20, w, 20, ST77XX_BLACK);
}

//надпись
// x, y — координаты левого верхнего угла текста
void drawText(int x, int y, const char* text, uint16_t color) {  
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(color);
  u8g2.setCursor(x, y); 
  u8g2.print(text);
}

void arrowRight(int x, int y, int len, uint16_t color) {
  int head = 12, wing = 7;
  tft.drawLine(x, y, x + len - head, y, color);
  tft.fillTriangle(x + len, y,               // остриё справа
                   x + len - head, y - wing,
                   x + len - head, y + wing, color);
}

// Стрелка влево из точки (x, y) длиной len
void arrowLeft(int x, int y, int len, uint16_t color) {
  int head = 12, wing = 7;
  tft.drawLine(x, y, x - len + head, y, color);
  tft.fillTriangle(x - len, y,               // остриё слева
                   x - len + head, y - wing,
                   x - len + head, y + wing, color);
}
//<--|--> Розжим
void clamping(uint16_t color, long Bar){
tft.fillRect(10, 10, 130, 55, ST77XX_BLACK);
int cx = 70;      // центр (бывший x курсора)
int cy = 30;       // y — центр стрелки (базовая линия текста была на 10, линии ставим на 16)
int gap = 8;       // зазор между баром и стрелками
int len = 40;      // длина каждой стрелки

// Бар по центру (маленькая вертикальная полоска, как символ "|")
tft.fillRect(cx - 2, cy - 12, 4, 24, ST77XX_WHITE);

// <-- от бара влево
arrowLeft(cx - gap, cy, len, color);

// --> от бара вправо
arrowRight(cx + gap, cy, len, color);

  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);
  u8g2.setCursor(20, 60);
  u8g2.print("BAR = ");

  u8g2.setForegroundColor(color); 
  u8g2.setCursor(80, 60);
  u8g2.print(Bar);
}

//-->|<-- Зажим
void drawClamp(uint16_t color, long Bar){
tft.fillRect(10, 10, 130, 55, ST77XX_BLACK);
int cx = 70;      // центр (бывший x курсора)
int cy = 30;       // y — центр стрелки (базовая линия текста была на 10, линии ставим на 16)
int gap = 8;       // зазор между баром и стрелками
int len = 40;      // длина каждой стрелки

// Бар по центру (маленькая вертикальная полоска, как символ "|")
tft.fillRect(cx - 2, cy - 12, 4, 24, ST77XX_WHITE);

// -->|<--  : стрелки упираются в бар
arrowRight(cx - gap - len, cy, len, color);  // слева, остриё у бара
arrowLeft(cx + gap + len, cy, len, color);   // справа, остриё у бара
  
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);       
  u8g2.setCursor(20, 60);
  u8g2.print("BAR = ");

  u8g2.setForegroundColor(color); 
  u8g2.setCursor(80, 60);
  u8g2.print(Bar);
}
//ДВИГАТЕЛь
void MOTOR(uint16_t RPM, uint16_t color_RPM, int8_t DVS_t, uint16_t color_DVS_t){
  //линия 
  tft.fillRect(0, 66, tft.width(), 1, ST77XX_ORANGE);
  //обороты двигателя
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(20, 90);
  u8g2.print("MOTOR RPM ");
  
   if(RPM < 1000 && RPM == 990){
     DEL(35, 115);
   }
  u8g2.setForegroundColor(color_RPM);
  u8g2.setCursor(35, 115);
  u8g2.print(RPM);

  //температура двигателя
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(190, 90);
  u8g2.print("DVS t");

  u8g2.setForegroundColor(color_DVS_t);
  u8g2.setCursor(220, 115);
  u8g2.print(DVS_t);
}
//ГИДРАВЛИКА
void HYDRAULICS(int level, uint16_t color_level, int HYD_t, uint16_t color_HYD_t){
  //ЛИНИЯ 
  tft.fillRect(0, 121, tft.width(), 1, ST77XX_ORANGE);

  //РОВЕНЬ ГИДРАВЛИКИ
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(20, 143);
  u8g2.print("HYDR level %");

  u8g2.setForegroundColor(color_level);
  u8g2.setCursor(35, 170);
  u8g2.print(level);

  //Температура гидравлики
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(190, 143);
  u8g2.print("HYDR t ");

  u8g2.setForegroundColor(color_HYD_t);
  u8g2.setCursor(220, 170);
  u8g2.print(HYD_t);
}
//ТЕМПЕРАТУРА трансмисии, уровень топлива
void onboard_monitor(int Fuel_Tank, uint16_t color_T, int Transmission, uint16_t color_TR){
  //ЛИНИЯ 
  tft.fillRect(0, 176, tft.width(), 1, ST77XX_ORANGE);

  //Уровень топлива
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(20, 200);
  u8g2.print("FUEL TANK %");

  u8g2.setForegroundColor(color_T);
  u8g2.setCursor(35, 227);
  u8g2.print(Fuel_Tank);
  
  //температура трансмисии
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(160, 200);
  u8g2.print("TRANSMISSION t");

  u8g2.setForegroundColor(color_TR);
  u8g2.setCursor(220, 227);
  u8g2.print(Transmission);

}

// амплитуда
void AMPLITUDA(){
  static bool flag = false;
   u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(160, 20);
  u8g2.print("Amplitude ");
  if(AMPL_ON_OFF()){
    if(flag){
      DEL(250, 20);
      flag = false;
    }
    u8g2.printf("ON");
  }else{
    u8g2.printf("OFF");
    flag = true;
  }
  //Вывод значений потенциометра
  uint16_t amp = PIN_AMPL_COUNT();
  static uint16_t flag_amp = 0xFFFF;
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(160, 60);
  if(amp == flag_amp){    
    return;
  }
  DEL(160, 60);
  u8g2.print(PIN_AMPL_COUNT());
  flag_amp = amp;
}