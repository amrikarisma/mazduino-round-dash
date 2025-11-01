#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H

#include <TFT_eSPI.h>
#include "splash/mazduino.h"
#include "splash/asamada92.h"

// Function declarations
void showAnimatedSplashScreen(TFT_eSPI& tft);
void showMazduinoLogo(TFT_eSPI& tft);
void showAsamada92Logo(TFT_eSPI& tft);
void drawLoadingProgress(TFT_eSPI& tft, int progress);

#endif // SPLASHSCREEN_H
