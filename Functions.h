#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include <SSD1306Wire.h>

extern SSD1306Wire displaySSD1306;

extern float tempBmp,pressBmp, tempAht, humAht;
extern int aPinVal, loopStatusCount, watchdogCount, reasonRestart;
extern int resetCount;
extern const int humTreshold = 60, pressDeviation = 10;

#endif