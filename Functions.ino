void printWeather (){

  //display.displayOn();
  display.clear();

  display.setFont(ArialMT_Plain_24);
  display.drawString(10, 5, "B " + String(humAht, 0) + "");
  display.drawString(60, 5, "%");

  // display.drawString(0, 20, "T " + String(AHT10.getTemperature()) + " 'C");
  display.drawString(10, 38, "D " + String(pressBmp, 1));

  display.setFont(ArialMT_Plain_16);
  display.drawString(93, 0, "" + String(tempAht, 1) + "'");
  display.drawString(97, 18, "MM.");
  display.drawString(97, 33, "PT.");
  display.drawString(97, 47, "CT.");

  display.drawRect(9, 6, 75, 25);
  display.drawLine(9, 39, 9, 63);
  display.drawLine(9, 63, 126, 63);
  display.drawLine(126, 63, 126, 18);
  display.drawLine(126, 18, 93, 18);
  display.drawLine(93, 18, 93, 39);
  display.drawLine(93, 39, 9, 39);

  display.display();
}
void ledOnOff(){

  if (humAht > 50){
    digitalWrite(lpR, HIGH);
  }
  else {
    digitalWrite(lpR, LOW);
  }

  if (pressBmp > 756 | pressBmp < 736 ){
    digitalWrite(lpB, HIGH);
  }
  else {
    digitalWrite(lpB, LOW);
  }
}
