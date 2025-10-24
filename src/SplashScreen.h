#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H

#include <TFT_eSPI.h>
#include "splash/mazduino.h"

// Function declarations
void showAnimatedSplashScreen(TFT_eSPI& tft);
void showMazduinoLogo(TFT_eSPI& tft);
void drawLoadingProgress(TFT_eSPI& tft, int progress);

#endif // SPLASHSCREEN_H
