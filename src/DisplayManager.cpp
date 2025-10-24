#include "DisplayManager.h"
#include "Config.h"
#include "DataTypes.h"
#include "DisplayConfig.h"
#include "DisplayRoundConfig.h"
#include "drawing_utils.h"
#include "SplashScreen.h"
#include "NotoSansBold15.h"
#include "NotoSansBold36.h"
#include <EEPROM.h>
#if ENABLE_SIMULATOR
#include "Simulator.h"
#endif

TFT_eSPI display = TFT_eSPI();
TFT_eSprite spr = TFT_eSprite(&display);

void setupDisplay() {
  display.init();
  display.setRotation(0); // Changed from 3 to 0 for round display
  // Initialize display configuration
  initializeDisplayConfig();
}

void drawSplashScreenWithImage() {
  // Use the new modular animated splash screen
  showAnimatedSplashScreen(display);
}

void drawConfigurablePanels(bool setup) {
  // Round display panel positioning - arranged in circular pattern
  // Limited to 6 panels to fit comfortably in 240x240 round display
  
  // Draw each enabled panel (limit to MAX_ROUND_PANELS)
  int panelsToShow = (currentDisplayConfig.activePanelCount < MAX_ROUND_PANELS) ? 
                     currentDisplayConfig.activePanelCount : MAX_ROUND_PANELS;
  for (int i = 0; i < panelsToShow; i++) {
    DisplayPanel &panel = currentDisplayConfig.panels[i];
    if (panel.enabled && panel.position < MAX_ROUND_PANELS) {
      drawModularDataPanel(panel, setup);
    }
  }
}

void drawModularDataPanel(const DisplayPanel &panel, bool setup) {
  // Use round display panel positions
  if (panel.position >= MAX_ROUND_PANELS) return;
  
  int x = ROUND_PANEL_POSITIONS[panel.position][0];
  int y = ROUND_PANEL_POSITIONS[panel.position][1];
  
  // Get current value
  float currentValue = getDataValue(panel.dataSource);
  
  // Get color based on data source and value
  uint16_t color = getDataSourceColor(panel.dataSource, currentValue);
  
  // Use existing drawDataBox function with enhanced parameters
  static float lastValues[MAX_ROUND_PANELS] = {-999, -999, -999, -999, -999, -999, -999, -999};
  
  if (setup || lastValues[panel.position] != currentValue) {
    drawDataBox(x, y, panel.label, currentValue, color, lastValues[panel.position], panel.decimals, setup);
    lastValues[panel.position] = currentValue;
  }
}

void drawConfigurableIndicators() {
  // Draw indicators in 2 columns layout (3 indicators per column, max 6 total)
  int currentPosition = 0;
  
  for (int i = 0; i < currentDisplayConfig.activeIndicatorCount && currentPosition < MAX_ROUND_INDICATORS; i++) {
    IndicatorConfig &indicator = currentDisplayConfig.indicators[i];
    if (indicator.enabled) {
      // Calculate column and row position
      int column = currentPosition / INDICATORS_PER_COLUMN; // 0 = left column, 1 = right column
      int row = currentPosition % INDICATORS_PER_COLUMN;    // 0, 1, 2 for each column
      
      // Calculate X position based on column
      int indicatorX = (column == 0) ? INDICATOR_LEFT_COL_X : INDICATOR_RIGHT_COL_X;
      
      // Calculate Y position based on row
      int indicatorY = INDICATOR_START_Y + (row * INDICATOR_ROW_HEIGHT);
      
      // Get indicator state
      bool state = getIndicatorValue(indicator.indicator);
      
      // Draw button centered on calculated position
      int x = indicatorX - (BUTTON_WIDTH / 2); // Center the button horizontally
      int y = indicatorY;
      
      drawSmallButton(x, y, indicator.label, state);
      currentPosition++;
    }
  }
}

// New function to replace itemDraw with configurable panels
void drawConfigurableData(bool setup) {
  // Draw RPM as large number in center (with larger font)
  static uint32_t lastRpmUpdate = 0;
  if (lastRpm != rpm || setup || (millis() - lastRpmUpdate > 100)) {
    // Use larger font for RPM
    spr.loadFont(AA_FONT_RPM); // Use large font for RPM
    spr.createSprite(140, 60); // Larger sprite for bigger font
    // spr.fillSprite(TFT_BLACK);
    spr.setTextColor(TFT_WHITE, TFT_BLACK, false);
    spr.setTextDatum(MC_DATUM); // Middle center
    spr.drawNumber(rpm, 70, 30); // Center in sprite
    spr.pushSprite(RPM_TEXT_X - 70, RPM_TEXT_Y - 30); // Center on display
    spr.deleteSprite();
    lastRpm = rpm;
    lastRpmUpdate = millis();
  }
  
  // Draw configurable panels with reduced frequency
  static uint32_t lastPanelUpdate = 0;
  if (setup || (millis() - lastPanelUpdate > 50)) { // Update panels every 50ms max
    drawConfigurablePanels(setup);
    lastPanelUpdate = millis();
  }
  
  // Draw configurable indicators with reduced frequency
  static uint32_t lastIndicatorUpdate = 0;
  if (setup || (millis() - lastIndicatorUpdate > 100)) { // Update indicators every 100ms max
    drawConfigurableIndicators();
    lastIndicatorUpdate = millis();
  }
}

void startUpDisplay() {
  display.fillScreen(TFT_BLACK);
  display.loadFont(AA_FONT_SMALL);
  spr.setColorDepth(16);
  display.setTextColor(TFT_WHITE, TFT_BLACK);
  display.drawString("RPM", RPM_TEXT_X - 15, RPM_TEXT_Y - 35); // Positioned above RPM value, higher up
  
  // Use configurable display system
  drawConfigurableData(true);
  
  // Simple startup animation with RPM numbers and circular graph
  spr.loadFont(AA_FONT_RPM); // Use large font for startup
  for (int i = 6000; i >= 0; i -= 500) {
    // Draw RPM number
    spr.createSprite(140, 60);
    // spr.fillSprite(TFT_BLACK);
    spr.setTextColor(TFT_WHITE, TFT_BLACK, false);
    spr.setTextDatum(MC_DATUM);
    spr.drawNumber(i, 70, 30);
    spr.pushSprite(RPM_TEXT_X - 70, RPM_TEXT_Y - 30);
    spr.deleteSprite();
    delay(50); // Brief animation
  }
}

void drawDataBox(int x, int y, const char *label, const float value, uint16_t labelColor, const float valueToCompare, const int decimal, bool setup) {
  // Adapted dimensions for round display
  const int BOX_WIDTH = PANEL_WIDTH;   // 70
  const int BOX_HEIGHT = PANEL_HEIGHT; // 55
  const int LABEL_HEIGHT = PANEL_LABEL_HEIGHT; // 35

  if (setup) {
    // Clear the entire data box area first only during setup
    display.fillRect(x, y, BOX_WIDTH, BOX_HEIGHT, TFT_BLACK);
    
    spr.loadFont(AA_FONT_SMALL);
    spr.createSprite(BOX_WIDTH, LABEL_HEIGHT);
    spr.setTextColor(labelColor, TFT_BLACK, false);
    spr.setTextDatum(TC_DATUM);
    spr.drawString(label, BOX_WIDTH/2, 5);
    
    // Adjust position for specific labels to avoid overlap with RPM
    if (strcmp(label, "AFR") == 0) {
      spr.pushSprite(x - 10, y);
    } else {
      spr.pushSprite(x, y);
    }
    spr.deleteSprite();
  }
  
  if (setup || valueToCompare != value) {
    spr.loadFont(AA_FONT_LARGE);
    spr.createSprite(BOX_WIDTH, LABEL_HEIGHT);
    spr.setTextDatum(TC_DATUM);
    spr_width = spr.textWidth("333");
    spr.setTextColor(labelColor, TFT_BLACK, false);
    if (decimal > 0) {
      spr.drawFloat(value, decimal, BOX_WIDTH/2, 5);
    } else {
      spr.drawNumber(value, BOX_WIDTH/2, 5);
    }
    
    // Adjust value position to match label adjustment
    if (strcmp(label, "AFR") == 0) {
      spr.pushSprite(x - 10, y + LABEL_HEIGHT - 15);
    } else {
      spr.pushSprite(x, y + LABEL_HEIGHT - 15);
    }
    spr.deleteSprite();
  }
}

void drawData() {
  // Use configurable display system with performance optimizations
  drawConfigurableData(false);
  
#if ENABLE_SIMULATOR
  // Draw simulator indicator if simulator is active (with reduced update frequency)
  static uint8_t lastSimMode = SIMULATOR_MODE_OFF;
  static uint32_t lastSimUpdate = 0;
  uint8_t currentSimMode = getSimulatorMode();
  
  // Only redraw if simulator mode has changed or every 500ms
  if (currentSimMode != lastSimMode || (millis() - lastSimUpdate > 500)) {
    if (currentSimMode != SIMULATOR_MODE_OFF) {
      // Clear the SIM area first
      display.fillRect(SIM_TEXT_X - 25, SIM_TEXT_Y, 25, 15, TFT_BLACK);
      
      // Draw SIM indicator
      display.loadFont(AA_FONT_SMALL);
      display.setTextColor(TFT_YELLOW, TFT_BLACK);
      display.setTextDatum(TR_DATUM);
      display.drawString("SIM", SIM_TEXT_X, SIM_TEXT_Y);
    } else {
      // Clear the SIM indicator when simulator is turned off
      display.fillRect(SIM_TEXT_X - 25, SIM_TEXT_Y, 25, 15, TFT_BLACK);
    }
    
    lastSimMode = currentSimMode;
    lastSimUpdate = millis();
  }
#endif

  // Draw communication mode indicator (top left) with reduced update frequency
  static bool lastCommMode = true;  // Track changes
  static String lastCommText = "";
  static uint32_t lastCommUpdate = 0;
  
  String currentCommText = isCANMode ? "CAN" : "SER";
  
  // Only redraw if communication mode has changed or every 1000ms
  if (isCANMode != lastCommMode || currentCommText != lastCommText || (millis() - lastCommUpdate > 1000)) {
    // Clear the comm mode area first
    display.fillRect(COMM_TEXT_X, COMM_TEXT_Y, 35, 15, TFT_BLACK);
    
    // Draw new communication mode
    display.loadFont(AA_FONT_SMALL);
    display.setTextColor(isCANMode ? TFT_GREEN : TFT_ORANGE, TFT_BLACK);
    display.setTextDatum(TL_DATUM);
    display.drawString(currentCommText, COMM_TEXT_X, COMM_TEXT_Y);
    
    lastCommMode = isCANMode;
    lastCommText = currentCommText;
    lastCommUpdate = millis();
  }

#if ENABLE_DEBUG_MODE
  static bool lastDebugMode = false;
  static String lastDebugInfo = "";
  
  if (debugMode) {
    // Create debug info string - show only essential info in one line (shortened for round display)
    String debugInfo = "CPU:" + String(cpuUsage, 1) + "% FPS:" + String(fps, 1);
    
    if (debugInfo != lastDebugInfo || !lastDebugMode) {
      // Clear the debug area first to prevent font overlap
      display.fillRect(DEBUG_TEXT_X - 50, DEBUG_TEXT_Y, 100, 15, TFT_BLACK);
      
      // Draw debug info
      display.loadFont(AA_FONT_SMALL);
      display.setTextColor(TFT_CYAN, TFT_BLACK);
      display.setTextDatum(TC_DATUM);
      display.drawString(debugInfo, DEBUG_TEXT_X, DEBUG_TEXT_Y);
      
      lastDebugInfo = debugInfo;
    }
    
    lastDebugMode = true;
  } else {
    // Clear debug area when debug mode is turned off
    if (lastDebugMode) {
      // Clear the top center area where debug info was displayed
      display.fillRect(DEBUG_TEXT_X - 50, DEBUG_TEXT_Y, 100, 15, TFT_BLACK);
      lastDebugMode = false;
      lastDebugInfo = "";
    }
  }
#endif
}
