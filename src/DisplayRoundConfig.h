#ifndef DISPLAY_ROUND_CONFIG_H
#define DISPLAY_ROUND_CONFIG_H

// Round display configuration for 240x240 resolution
// Conversion from original 480x320 layout

// Display dimensions
#define ROUND_DISPLAY_WIDTH 240
#define ROUND_DISPLAY_HEIGHT 240
#define ROUND_DISPLAY_CENTER_X 120
#define ROUND_DISPLAY_CENTER_Y 120

// Scale factors from original 480x320 to 240x240
#define SCALE_X 0.5f  // 240/480 = 0.5
#define SCALE_Y 0.75f // 240/320 = 0.75

// For round display, we need to consider the circular area
// Effective circular area diameter is about 220px (leaving 10px margin)
#define EFFECTIVE_RADIUS 110
#define MARGIN_FROM_EDGE 10

// Font scaling for readability on smaller display
#define FONT_SCALE_FACTOR 0.6f

// Data panel dimensions (scaled down for round display with better proportions)
#define PANEL_WIDTH 50   // Slightly increased from 65
#define PANEL_HEIGHT 55  // Increased from 50 for better text fit
#define PANEL_LABEL_HEIGHT 35  // Increased from 25 for better font fit

// Button dimensions for indicators
#define BUTTON_WIDTH 45  // Original: 50 * 0.7
#define BUTTON_HEIGHT 20 // Original: 30 * 0.67

// RPM bar configuration for round display
#define RPM_BAR_BLOCKS 20    // Reduced from 30 to fit circular layout
#define RPM_BAR_BLOCK_WIDTH 4   // Reduced from 6
#define RPM_BAR_BLOCK_HEIGHT 40 // Reduced from 70
#define RPM_BAR_SPACING 1       // Reduced from 2
#define RPM_BAR_START_X 40      // Adjusted for centered layout
#define RPM_BAR_START_Y 40      // Adjusted for centered layout

// Text positioning offsets for round layout
#define RPM_TEXT_X 120  // Center of display
#define RPM_TEXT_Y 120  // Center of display for larger font

// RPM Circular Graph Configuration
#define RPM_CIRCLE_CENTER_X 120     // Center of circular graph
#define RPM_CIRCLE_CENTER_Y 120     // Center of circular graph
#define RPM_CIRCLE_RADIUS 120       // Radius of RPM circle
#define RPM_CIRCLE_WIDTH 2          // Width of RPM arc
#define RPM_MAX_VALUE 7000          // Maximum RPM for full circle
#define RPM_START_ANGLE 90          // Start angle (bottom of circle)
#define RPM_CIRCLE_SEGMENTS 36      // Number of segments for smooth arc

// RPM Font Configuration
#define RPM_FONT_SIZE_LARGE 1       // Use larger font for RPM value

// Panel positions for round layout (arranged in circular pattern)
// We'll use 8 panels max to support voltage and CLT
#define MAX_ROUND_PANELS 8

// Panel positions arranged in circular pattern around center (optimized for round display)
static const int ROUND_PANEL_POSITIONS[MAX_ROUND_PANELS][2] = {
    {60, 10},   // Position 0: Top-left
    {135, 10},  // Position 1: Top-right 
    {5, 60},   // Position 2: Left center
    {180, 60},  // Position 3: Right center
    {0, 110},   // Position 4: Bottom-left
    {190, 110}, // Position 5: Bottom-right
    {10, 160},  // Position 6: Bottom area left (for Voltage)
    {170, 160}  // Position 7: Bottom area right (for CLT)
};

// Indicator positions (2 columns, 3 rows each, 6 indicators total)
#define INDICATOR_LEFT_COL_X 95    // Left column X position
#define INDICATOR_RIGHT_COL_X 145  // Right column X position  
#define INDICATOR_START_Y 160      // Starting Y position
#define INDICATOR_ROW_HEIGHT 20    // Height spacing between rows
#define INDICATOR_COL_SPACING 80   // Horizontal spacing between columns
#define MAX_ROUND_INDICATORS 6     // Maximum 6 indicators (2 columns x 3 rows)
#define INDICATORS_PER_COLUMN 3    // 3 indicators per column max

// Debug text position (top center)
#define DEBUG_TEXT_X 120
#define DEBUG_TEXT_Y 10

// Communication mode indicator (top-left corner)
#define COMM_TEXT_X 5
#define COMM_TEXT_Y 5

// Simulator indicator (top-right corner)  
#define SIM_TEXT_X 235
#define SIM_TEXT_Y 5

#endif // DISPLAY_ROUND_CONFIG_H