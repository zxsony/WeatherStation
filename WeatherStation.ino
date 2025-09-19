#include <Wire.h>
#include <Aht10Adv.h>
#include <SSD1306Wire.h>
#include "BMP085.h"
#include <Ticker.h>
extern "C" {
#include <user_interface.h>
}

#define sda 5
#define scl 14
#define lpG 12
#define lpB 13
#define lpR 15
#define aPin A0
#define bPin 4
#define DEBUG false

Aht10Adv sensorAHT10;
BMP085 sensorBMP180;
SSD1306Wire displaySSD1306(0x3c, sda, scl);
Ticker watchdogTick;

const int humTreshold = 60, pressDeviation = 10;

bool flip, bPinState;
float tempBmp,pressBmp, tempAht, humAht;
int aPinVal, loopStatusCount, watchdogCount, reasonRestart;
int resetCount __attribute__ ((section(".noinit")));


void setup() {
  watchdogTick.attach(1, ISRwatchdog);
  flip = true;
  loopStatusCount = 0;
  watchdogCount = 0;

  pinMode(lpG, OUTPUT);
  pinMode(lpB, OUTPUT);
  pinMode(lpR, OUTPUT);
  digitalWrite(lpG, LOW);
  digitalWrite(lpB, LOW);
  digitalWrite(lpR, LOW);
  
  pinMode(bPin, INPUT);

  Serial.begin(115200);
  Serial.println();
  rst_info *resetInfo;
  resetInfo = ESP.getResetInfoPtr();
  reasonRestart = (*resetInfo).reason;
  if (reasonRestart == 0) resetCount = 0;

  Wire.begin(sda, scl); //5, 14
  if(sensorAHT10.begin(eAHT10Address_Low))
    Serial.println("Init sensorAHT10 Sucess.");
  else
    Serial.println("Init sensorAHT10 Failure.");
  sensorAHT10.reset();
  sensorBMP180.init();
  displaySSD1306.init();
  // displaySSD1306.flipScreenVertically();

}

void loop() {
  tempBmp = sensorBMP180.bmp085GetTemperature(sensorBMP180.bmp085ReadUT()); //Get the temperature, bmp085ReadUT MUST be called first
  pressBmp = sensorBMP180.bmp085GetPressure(sensorBMP180.bmp085ReadUP()) * 0.0075;//Get the temperature mm.rt.st
  tempAht = sensorAHT10.getTemperature()-2;
  humAht = sensorAHT10.getHumidity(); //-2

  aPinVal = analogRead(aPin);
  bPinState = digitalRead(bPin);

#if DEBUG
  Serial.println(String("AHT ")+"Humidity(%RH):\t"+humAht+"%");
  Serial.println(String("AHT ")+"Temperature(℃):\t"+tempAht+"℃");
  Serial.println(String("BMP ")+"Pressure(mm.rt.st):\t"+pressBmp+" mm.rt.st");
  Serial.println(String("BMP ")+"Temperature(℃):\t"+tempBmp+"℃");

  Serial.print("resetInfo.reasonRestart ");
  Serial.println(reasonRestart);
#endif

  if(flip){
    displaySSD1306.setContrast(50, 20, 20);//min 1, 16, 10
    //flip = false;
  }
  else{
  displaySSD1306.setContrast(1, 20, 64);//max 100, 241, 64  
  flip = true;
  }
 //if (reasonRestart == 0)   displaySSD1306.clear();

  if (bPinState && loopStatusCount == 0){
    if(aPinVal > 10){
      displaySSD1306.displayOn();
      printWeather();
    }
    else{
      displaySSD1306.displayOff();
    }
  }
  else {
    if (!bPinState && loopStatusCount == 0) loopStatusCount = 15; //15
  }
  
  if (loopStatusCount > 0) {
    printStatus();
  }

  ledOnOff();

  // ESP.deepSleep(30e6);

  if (loopStatusCount > 0) loopStatusCount --;

  #if DEBUG
  Serial.println(String("loopStatusCount ") + loopStatusCount);
  Serial.println(String("watchdogCount ") + watchdogCount);
  Serial.println(String("resetCount ") + resetCount);
  #endif

  if (loopStatusCount == 0) watchdogCount = 0;
  delay(2000);
}
