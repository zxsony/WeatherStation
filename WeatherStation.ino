#include <Wire.h>
#include <Aht10Adv.h>
#include <SSD1306Wire.h>
#include "BMP085.h"
// extern "C" {
// #include <user_interface.h>
// }

#define sda 5
#define scl 14
#define lpG 12
#define lpB 13
#define lpR 15
#define bPin 4

Aht10Adv AHT10;
// SSD1306Wire display(0x3c, 5, 13);
SSD1306Wire display(0x3c, sda, scl);
bool flip, bPinState;
float tempBmp, tempAht;
float pressBmp;
float humAht;
int aPinVal;
int loopCount = 0;
const int aPin = A0;
//int reason;
BMP085 myBarometer;

void setup() {
  flip = true;

  pinMode(lpG, OUTPUT);
  pinMode(lpB, OUTPUT);
  pinMode(lpR, OUTPUT);

  pinMode(bPin, INPUT);


  digitalWrite(lpG, LOW);
  digitalWrite(lpB, LOW);
  digitalWrite(lpR, LOW);

  Serial.begin(115200);
  Serial.println();
  // rst_info *resetInfo;
  // resetInfo = ESP.getResetInfoPtr();
  // reason = (*resetInfo).reason;
  // Serial.print("resetInfo.reason ");
  // Serial.println(reason);


  Wire.begin(sda, scl); //5, 14
  if(AHT10.begin(eAHT10Address_Low))
    Serial.println("Init AHT10 Sucess.");
  else
    Serial.println("Init AHT10 Failure.");
  AHT10.reset();
  display.init();
  // display.flipScreenVertically();
  myBarometer.init();

}

void loop() {
  tempBmp = myBarometer.bmp085GetTemperature(myBarometer.bmp085ReadUT()); //Get the temperature, bmp085ReadUT MUST be called first
  pressBmp = myBarometer.bmp085GetPressure(myBarometer.bmp085ReadUP()) * 0.0075;//Get the temperature mm.rt.st
  tempAht = AHT10.getTemperature()-2;
  humAht = AHT10.getHumidity(); //-2

  aPinVal = analogRead(aPin);
  bPinState = digitalRead(bPin);

  Serial.println(String("AHT ")+"Humidity(%RH):\t"+humAht+"%");
  Serial.println(String("AHT ")+"Temperature(℃):\t"+tempAht+"℃");
  Serial.println(String("BMP ")+"Pressure(mm.rt.st):\t"+pressBmp+" mm.rt.st");
  Serial.println(String("BMP ")+"Temperature(℃):\t"+tempBmp+"℃");

  // Serial.println(String("")+"pressure\t"+(pressure * 0.0075)+"mm.rt.st");
  //AHT10.readStatus();
  // Serial.println(String("")+"Dewpoint(℃):\t\t"+AHT10.GetDewPoint()+"℃");
  if(flip){
    display.setContrast(50, 20, 20);//min 1, 16, 10
    //flip = false;
  }
  else{
  display.setContrast(1, 20, 64);//max 100, 241, 64  
  flip = true;
  }
 //if (reason == 0)   display.clear();

  
  if (bPinState && loopCount == 0){
    if(aPinVal > 10){
      display.displayOn();
      printWeather();
    }
    else{
      display.displayOff();
    }
    
  }
  else {
    if (!bPinState && loopCount == 0) loopCount = 15;
  }
  
  if (loopCount > 0) {
    display.displayOn();
    display.clear();
    display.setFont(ArialMT_Plain_24);
    display.drawString(10, 5, "P " + String(aPinVal) + "");
    display.display();
  }

  ledOnOff();


  // ESP.deepSleep(30e6);


  if (loopCount > 0) loopCount --;
  Serial.println(String("loopCount ") + loopCount);

  delay(2000);
}
