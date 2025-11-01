#include "SplashScreen.h"

void showAnimatedSplashScreen(TFT_eSPI& tft) {
    // Clear screen with black background
    tft.fillScreen(TFT_BLACK);
    
    // Show the ASAMADA92 logo
    showAsamada92Logo(tft);
    
    // Add a short loading animation
    for (int i = 0; i <= 100; i += 10) {
        drawLoadingProgress(tft, i);
        delay(100); // Small delay for animation effect
    }
    
    // Keep logo visible for a moment
    delay(1000);
}

void showMazduinoLogo(TFT_eSPI& tft) {
    // Now shows ASAMADA92 logo instead of Mazduino
    displayAsamada92Splash(tft);
}

void showAsamada92Logo(TFT_eSPI& tft) {
    // Use the ASAMADA92 splash function
    displayAsamada92Splash(tft);
}

void drawLoadingProgress(TFT_eSPI& tft, int progress) {
    // Draw a simple progress bar at the bottom of the screen
    int barWidth = 150;
    int barHeight = 6;
    int barX = (tft.width() - barWidth) / 2;
    int barY = tft.height() - 30;
    
    // Draw progress bar background
    tft.drawRect(barX, barY, barWidth, barHeight, TFT_WHITE);
    
    // Draw progress fill
    int fillWidth = (barWidth - 2) * progress / 100;
    if (fillWidth > 0) {
        tft.fillRect(barX + 1, barY + 1, fillWidth, barHeight - 2, TFT_GREEN);
    }
    
    // Clear text area to prevent overlapping
    int textAreaY = barY + barHeight + 5;
    tft.fillRect(barX, textAreaY - 2, barWidth, 12, TFT_BLACK);
    
    // Draw progress number (without % symbol to avoid string issues)
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextSize(1);
    tft.setTextDatum(MC_DATUM); // Middle center alignment
    tft.drawNumber(progress, tft.width() / 2, textAreaY + 4);
}