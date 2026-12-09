#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <U8g2_for_Adafruit_GFX.h>
#include "pin_config.h"
#include "Vibrator_display.h"
#include "Radio.h"

SPIClass SPI_2(nRF_MOSI, nRF_MISO, nRF_SCK);

RF24 radio(RF_CE, RF_CSN);        // CE, CSN
const uint64_t pipe = 0xAABBCCDD11LL;

//Настройки радио
void radio_init(){
    SPI_2.begin();
  if (!radio.begin(&SPI_2)) {
    drawText(80, 50, "error now RADIO", ST77XX_RED);
    while (1) delay(10);
  }

  Serial.print("RF connected: ");
  Serial.println(radio.isChipConnected() ? "YES" : "NO");

  // radio.setChannel(0x6f);
  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_MIN);
  radio.openWritingPipe(pipe);
 
// Открываем трубу на приём (для обоих)
  radio.openReadingPipe(0, pipe);
  // И трубу на передачу (тоже одинаковую)
  radio.openWritingPipe(pipe);
  radio.startListening();
}

uint8_t calc_crc(const Radio& p) {
  uint8_t crc = 0;
  const uint8_t* bytes = reinterpret_cast<const uint8_t*>(&p);
  for (uint8_t i = 0; i < sizeof(Radio) - 1; i++) {  // поле crc не считаем
    crc ^= bytes[i];
  }
  return crc;
}
void RX_line()
{
 
}

// Отправка только при изменении
bool TX_struct(Radio& p) {
  static Radio last = {0};
  static bool first = true;

  if (!first && memcmp(&p, &last, sizeof(Radio)) == 0) return true;

  p.seq++;
  p.crc = calc_crc(p);                  // вписали crc перед отправкой

  bool ok = radio.write(&p, sizeof(p)); // передатчику startListening не нужен

  if (ok) { last = p; first = false; }
  return ok;
}

void TX_strukt(Radio &r, uint8_t)
{

}
