#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <U8g2_for_Adafruit_GFX.h>
#include "pin_config.h"
#include "Vibrator_display.h"
#include <SPI.h>
#include <RF24.h>
#include <Radio.h>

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
void DEL(uint16_t x, uint8_t y){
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
//ВКЛ
void POW_Show(bool flag){
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);
  u8g2.setCursor(1, 75);
  u8g2.print("POW ");
  if(flag){ 
    u8g2.println("ON ");
  }
  else
  { u8g2.println("OFF");
  }
 //ЛИНИЯ
  tft.fillRect(0, 80, tft.width(), 1, ST77XX_ORANGE);
}
//Стартер
void STARTER_show(bool flag)
{
   u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);
  u8g2.setCursor(150, 75);
  u8g2.print("Starter ");
  if(flag){ 
    u8g2.println("ON ");
  }
  else
  {
     u8g2.println("OFF");
  }
}
//<--|--> Розжим
void unclench(uint16_t color, long Bar){
tft.fillRect(10, 93, 130, 40, ST77XX_BLACK);
int cx = 55;      // центр (бывший x курсора)
int cy = 100;       // y — центр стрелки (базовая линия текста была на 10, линии ставим на 16)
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
  u8g2.setCursor(1, 135);
  u8g2.print("BAR = ");

  u8g2.setForegroundColor(color); 
  
  u8g2.println(Bar);
}

//-->|<-- Зажим
void clamp(uint16_t color, long Bar){
tft.fillRect(5, 93, 130, 40, ST77XX_BLACK);
int cx = 55;      // центр (бывший x курсора)
int cy = 100;       // y — центр стрелки (базовая линия текста была на 10, линии ставим на 16)
int gap = 8;       // зазор между баром и стрелками
int len = 40;      // длина каждой стрелки

// Бар по центру (маленькая вертикальная полоска, как символ "|")
tft.fillRect(cx - 2, cy - 12, 4, 24, ST77XX_WHITE);

// -->|<--  : стрелки упираются в бар
arrowRight(cx - gap - len, cy, len, color);  // слева, остриё у бара
arrowLeft(cx + gap + len, cy, len, color);   // справа, остриё у бара
  
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);       
  u8g2.setCursor(1, 135);
  u8g2.print("BAR = ");

  u8g2.setForegroundColor(color); 
  
  u8g2.println(Bar);
}
// ВКЛ ВЫКЛ вибр
void state_Vibr(bool state){
   u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(225, 115);
  u8g2.print("VIBR ");
  if(state){
    u8g2.printf("ON ");
  }else{
    u8g2.printf("OFF");
  }
}
// ВИБРАЦИЯ
void VIBR(){
  //Вывод значений потенциометра
  uint16_t amp = PIN_VIBR_COUNT();
   p.vibr_analog = amp;
  static uint16_t flag_amp = 0xFFFF;
  if(amp == flag_amp){    
    return;
  }
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(255, 140);
  DEL(255, 140);
  u8g2.print(PIN_VIBR_COUNT());
  flag_amp = amp;
}

// АМПЛИТУДА
void AMP_Show ( /*int8_t AMP_count,*/ uint16_t color_AMP){
  //линия 
  tft.fillRect(0, 145, tft.width(), 1, ST77XX_ORANGE);
  //Амплитуда
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(235, 165);
  u8g2.print("AMPL");

  // u8g2.setForegroundColor(color_AMP);
  // u8g2.setCursor(255, 185);
  // u8g2.print( AMP_count );
  // u8g2.println(" ");
}
//=======================плюс минус=====================
void drawPlus(int16_t x, int16_t y, uint16_t color) {
  tft.fillRect(x + 4, y + 0,  2, 20, color);  // вертикальная линия
  tft.fillRect(x - 5, y + 9, 20,  2, color);   // перекладина
}

void drawMinus( int16_t x, int16_t y, uint16_t color) {
  tft.fillRect(x - 5, y + 9, 20, 2, color);
}
//ДВИГАТЕЛь
void MOTOR(uint16_t RPM, uint16_t color_RPM){
  //линия 
  tft.fillRect(0, 145, tft.width(), 1, ST77XX_ORANGE);
  //обороты двигателя
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(1, 165);
  u8g2.print("MOTOR RPM ");
  
   if(RPM < 1000 && RPM == 990){
     DEL(15, 185);
   }
  u8g2.setForegroundColor(color_RPM);
  u8g2.setCursor(15, 185);
  u8g2.print(RPM);
}
//Уровень гидравлики и топлива       
void HYDRAULICS_FUL_TANK(int Fuel_Tank, uint16_t color_T, int level, uint16_t color_level){
  //Уровень топлива
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(1, 215);
  u8g2.print("TANK %");

  u8g2.setForegroundColor(color_T);
  u8g2.setCursor(11, 235);
  u8g2.print(Fuel_Tank);

  //УРОВЕНЬ ГИДРАВЛИКИ
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(85, 215);
  u8g2.print("HYDR %");

  u8g2.setForegroundColor(color_level);
  u8g2.setCursor(95, 235);
  u8g2.print(level);

}
//ТЕМПЕРАТУРА трансмисии, температура гидравлики, температура двс
void onboard_monitor( int Transmission, uint16_t color_TR,  int HYD_t, uint16_t color_HYD_t, int8_t DVS_t, uint16_t color_DVS_t){

   //Температура гидравлики
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(165, 215);
  u8g2.print("HYDR t ");

  u8g2.setForegroundColor(color_HYD_t);
  u8g2.setCursor(175, 235);
  u8g2.print(HYD_t);

  //температура трансмисии
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(250, 215);
  u8g2.print("TFT t");

  u8g2.setForegroundColor(color_TR);
  u8g2.setCursor(260, 235);
  u8g2.print(Transmission);

  //температура двигателя
  u8g2.setFont(u8g2_font_10x20_mf); 
  u8g2.setForegroundColor(ST77XX_WHITE);           // белый
  u8g2.setCursor(120, 165);
  u8g2.print("DVS t");

  u8g2.setForegroundColor(color_DVS_t);
  u8g2.setCursor(130, 185);
  u8g2.print(DVS_t);

   //ЛИНИЯ ВЕРТИКАЛЬНАЯ
  tft.drawFastVLine(180, 145, 50, ST77XX_ORANGE);
   //ЛИНИЯ ГОРИЗОНТАЛЬНАЯ
  tft.fillRect(0, 195, tft.width(), 1, ST77XX_ORANGE);
}

//обновление и показ дисплея
void show_display(){
  //Количество топлива в баке и гидравлики
  HYDRAULICS_FUL_TANK(rx.fulTank_V, ST77XX_GREEN, rx.hydraulic_V, ST77XX_GREEN);  
//ТЕМПЕРАТУРА трансмисии, температура гидравлики
  onboard_monitor(rx.TFT_t, ST77XX_GREEN,  rx.HYDR_t, ST77XX_GREEN, rx.DVS_t, ST77XX_GREEN);
}
//------------------- Сообщение доставлено---------------------------------------
void TX_mes_inf(uint8_t answer)
{
  if(answer == 0){
    u8g2.setFont(u8g2_font_10x20_mf); 
    u8g2.setForegroundColor(ST77XX_WHITE);           // белый
    u8g2.setCursor(1, 20);
    u8g2.print("TX OK ");
  }
  else if(answer == 1){
    u8g2.setFont(u8g2_font_10x20_mf); 
    u8g2.setForegroundColor(ST77XX_WHITE);           // белый
    u8g2.setCursor(1, 20);
    u8g2.print("TX NOT");
  }
}
//-------------------потеря связи с приемником -----------------------------
void RX_mes_inf(bool reception){
  if(reception){
    u8g2.setFont(u8g2_font_10x20_mf); 
    u8g2.setForegroundColor(ST77XX_WHITE);           // белый
    u8g2.setCursor(250, 20);
    u8g2.print("RX OK ");
  }
  else{
    u8g2.setFont(u8g2_font_10x20_mf); 
    u8g2.setForegroundColor(ST77XX_WHITE);           // белый
    u8g2.setCursor(250, 20);
    u8g2.print("RX NOT");
  }
}

