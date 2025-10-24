#include "drawing_utils.h"
#include "DisplayRoundConfig.h"
#include <TFT_eSPI.h>

// External display objects
extern TFT_eSPI display;

void drawCenteredTextSmall(int x, int y, int w, int h, const char* text, int textSize, uint16_t color) {
  display.setTextDatum(MC_DATUM);
  display.setTextColor(color, TFT_BLACK);
  display.drawString(text, x, y); 
}

void drawSmallButton(int x, int y, const char* label, bool value) {
  const int BTN_WIDTH = BUTTON_WIDTH;   // Use round display button width
  const int BTN_HEIGHT = BUTTON_HEIGHT; // Use round display button height
  uint16_t activeColor = (label == "REV" || label == "LCH" ) ? TFT_RED : TFT_GREEN;
  uint16_t fillColor = value ? activeColor : TFT_WHITE; 
  display.drawRoundRect(x, y, BTN_WIDTH, BTN_HEIGHT, 3, fillColor); // Smaller corner radius
  drawCenteredTextSmall(x+BTN_WIDTH/2, y+BTN_HEIGHT/2, BTN_WIDTH, BTN_HEIGHT, label, 1, fillColor);
}

/* RPM Bar function disabled - using numeric RPM display only
void drawRPMBarBlocks(int rpm, int maxRPM) {
  static int lastFilledBlocks = -1; // Remember last state to avoid unnecessary redraws
  static uint32_t lastUpdate = 0;
  static bool firstRun = true;
  
  // Limit update frequency to reduce flicker - increased from 50ms to 75ms for better performance
  if (millis() - lastUpdate < 75) { // Update max every 75ms
    return;
  }
  lastUpdate = millis();
  
  // Round display RPM bar configuration
  int startX = RPM_BAR_START_X;     // Starting X position (40)
  int blockWidth = RPM_BAR_BLOCK_WIDTH;   // Width of each block (4)
  int blockHeight = RPM_BAR_BLOCK_HEIGHT; // Height of each block (40)
  int spacing = RPM_BAR_SPACING;      // Spacing between blocks (1)
  int numBlocks = RPM_BAR_BLOCKS;   // Total number of blocks (20)
  
  // Create Y positions array for round display (slightly curved)
  int startY[20] = {50, 48, 46, 44, 42, 41, 40, 40, 40, 40, 40, 40, 40, 40, 41, 42, 44, 46, 48, 50};

  // Calculate number of filled blocks based on RPM value
  int filledBlocks = 0;
  if (rpm > 0) {
    filledBlocks = map(rpm, 0, maxRPM, 1, numBlocks); // Start from 1, not 0
    filledBlocks = constrain(filledBlocks, 1, numBlocks); // Ensure 1-20 range when RPM > 0
  }
  // When RPM = 0, filledBlocks = 0 (no blocks lit)
  
  // Only redraw if the number of filled blocks has changed OR first run
  if (filledBlocks == lastFilledBlocks && !firstRun) {
    return;
  }

  // If first run, clear entire area and initialize all blocks as empty
  if (firstRun) {
    display.fillRect(startX - 5, 35, (blockWidth + spacing) * numBlocks + 10, blockHeight + 20, TFT_BLACK);
    // Draw all blocks as empty initially
    for (int i = 0; i < numBlocks; i++) {
      int blockX = startX + i * (blockWidth + spacing);
      int blockY = startY[i];
      display.fillRect(blockX, blockY, blockWidth, blockHeight, TFT_DARKGREY);
    }
    firstRun = false;
  }

  // Force update ALL blocks to ensure correct state
  for (int i = 0; i < numBlocks; i++) {
    int blockX = startX + i * (blockWidth + spacing);
    int blockY = startY[i];
    uint16_t color;
    
    // Determine color based on current state - VERY EXPLICIT
    if (rpm == 0) {
      // Force all blocks to be empty when RPM is 0
      color = TFT_DARKGREY;
    } else if (i < filledBlocks) {
      // Block should be filled when RPM > 0
      if (i < 10) {
        color = TFT_GREEN;   // Green for normal RPM
      } else if (i < 16) {
        color = TFT_ORANGE;  // Orange for high RPM
      } else {
        color = TFT_RED;     // Red for danger zone
      }
    } else {
      // Block should be empty
      color = TFT_DARKGREY;
    }
    
    // Only redraw if the color should change
    if (lastFilledBlocks == -1 || 
        (i < filledBlocks) != (i < lastFilledBlocks) ||
        (rpm == 0 && lastFilledBlocks > 0)) {
      display.fillRect(blockX, blockY, blockWidth, blockHeight, color);
    }
  }
  
  lastFilledBlocks = filledBlocks;
}
*/
