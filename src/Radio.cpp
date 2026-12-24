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
sendingMessage rx = {0};
//Настройки радио
void radio_init(){
    SPI_2.begin();
  if (!radio.begin(&SPI_2)) {
    drawText(80, 50, "error now RADIO", ST77XX_RED);
    while (1) delay(10);
  }

  // radio.setChannel(0x6f);
  radio.setAutoAck(true);     // без ACK — write не блокируется
  //radio.setRetries(15,15);
  radio.setChannel(76);
  radio.setDataRate(RF24_250KBPS); // RF24_250KBPS / RF24_1MBPS / RF24_2MBPS
  radio.setPALevel(RF24_PA_MAX);
 
// Открываем трубу на приём (для обоих)
  radio.openReadingPipe(1, pipe);
  radio.openWritingPipe(pipe);
  // И трубу на передачу (тоже одинаковую)

   radio.startListening();
}

void RX_line()
{  
  static uint32_t lastRx = 0;   // время последнего приёма
  static bool connected = false; // текущее состояние (чтобы не дёргать RX_mes_inf каждый цикл)

  if (radio.available()) {
    radio.read(&rx, sizeof(rx));
    lastRx = millis();
    if (!connected) {
      connected = true;
      RX_mes_inf(true);
    }
  }

  if (connected && (millis() - lastRx >= 2000)) {
    connected = false;
    RX_mes_inf(false);
  }
}
//передача массива
void TX_messeng(const pin_config& p){
  radio.stopListening();
  bool ok = radio.write(&p, sizeof(p));
  if(ok){
    TX_mes_inf(0);
  }
  else{
    TX_mes_inf(1);
  }
   radio.startListening();
}
