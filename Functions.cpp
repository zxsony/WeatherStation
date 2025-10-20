#include "Functions.h"
#include "Common.h"

void printWeather (){
  //displaySSD1306.displayOn();
  displaySSD1306.clear();

  displaySSD1306.setFont(ArialMT_Plain_24);
  displaySSD1306.drawString(10, 5, "B " + String(humAht, 0) + "");
  displaySSD1306.drawString(60, 5, "%");
  displaySSD1306.drawString(10, 38, "D " + String(pressBmp, 1));

  displaySSD1306.setFont(ArialMT_Plain_16);
  displaySSD1306.drawString(93, 0, "" + String(tempAht, 1) + "'");
  displaySSD1306.drawString(97, 18, "MM.");
  displaySSD1306.drawString(97, 33, "PT.");
  displaySSD1306.drawString(97, 47, "CT.");

  displaySSD1306.drawRect(9, 6, 75, 25);
  displaySSD1306.drawLine(9, 39, 9, 63);
  displaySSD1306.drawLine(9, 63, 126, 63);
  displaySSD1306.drawLine(126, 63, 126, 18);
  displaySSD1306.drawLine(126, 18, 93, 18);
  displaySSD1306.drawLine(93, 18, 93, 39);
  displaySSD1306.drawLine(93, 39, 9, 39);

  displaySSD1306.display();
}
void printStatus(){
    displaySSD1306.displayOn();
    displaySSD1306.clear();
    displaySSD1306.setFont(ArialMT_Plain_24);
    displaySSD1306.drawString(10, 5, "P " + String(aPinVal) + "");
    displaySSD1306.drawString(100, 5, "r" + String(reasonRestart) + "");
    displaySSD1306.drawString(10, 30, "Rc " + String(resetCount) + "");
    displaySSD1306.drawString(65, 30, "Lc " + String(loopStatusCount) + "");
    displaySSD1306.display();
}
void ledOnOff(){

  if (humAht > humTreshold){
    digitalWrite(lpR, HIGH);
  }
  else {
    digitalWrite(lpR, LOW);
  }

  if (pressBmp > 746 + pressDeviation | pressBmp < 746 - pressDeviation ){
    digitalWrite(lpB, HIGH);
  }
  else {
    digitalWrite(lpB, LOW);
  }

  if (resetCount > 0){
    digitalWrite(lpG, HIGH);
  }
  else{
    digitalWrite(lpG, LOW);
  }
}
void ISRwatchdog(){
  watchdogCount++;
  if (watchdogCount == 60){
    Serial.println();
    Serial.println("the watchdog bites!!!!!!!!!!");
    resetCount++;
    ESP.reset();
  }
}
