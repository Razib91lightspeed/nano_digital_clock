#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include <SPI.h>

#define TFT_CS     8  
#define TFT_RES    9  
#define TFT_A0    10  

Adafruit_GC9A01A tft = Adafruit_GC9A01A(TFT_CS, TFT_A0, TFT_RES);

// Set your current time and date here
int hours = 10;
int minutes = 12;
int seconds = 0;

int dayOfMonth = 22;
String dayOfWeek = "FRIDAY";
String monthText = "MAY";
int year = 2026;

// Screen center configuration
const int cX = 120; 
const int cY = 120;

// Hand lengths (Vintage style proportions)
const int hLength = 45; // Hour hand length
const int mLength = 70; // Minute hand length
const int sLength = 85; // Second hand length

// Track previous hand coordinates so we can erase them cleanly
int old_hX, old_hY, old_mX, old_mY, old_sX, old_sY;

unsigned long lastTickTime = 0;
bool showingClockMode = true; 
int screenSwitchCounter = 0; 

void setup() {
  tft.begin();
  tft.setRotation(0); 
  tft.fillScreen(GC9A01A_BLACK);
  
  // Render initial static vintage face
  drawClockDial();
  updateHandCoordinates();
  drawClockHands(GC9A01A_WHITE, GC9A01A_WHITE, GC9A01A_RED);
  
  lastTickTime = millis();
}

void loop() {
  unsigned long currentMillis = millis();

  // Core 1-second clock trigger
  if (currentMillis - lastTickTime >= 1000) {
    lastTickTime = currentMillis;
    
    seconds++;
    screenSwitchCounter++;
    
    // Standard clock logic rolling
    if (seconds >= 60) { seconds = 0; minutes++; }
    if (minutes >= 60) { minutes = 0; hours++; }
    if (hours >= 24) { hours = 0; dayOfMonth++; }

    // Every 7 seconds, toggle between the vintage clock and the text date
    if (screenSwitchCounter >= 7) {
      screenSwitchCounter = 0;
      showingClockMode = !showingClockMode;
      
      tft.fillCircle(cX, cY, 110, GC9A01A_BLACK); // Clear inside workspace
      
      if (showingClockMode) {
        drawClockDial();
        updateHandCoordinates();
        drawClockHands(GC9A01A_WHITE, GC9A01A_WHITE, GC9A01A_RED);
      } else {
        drawDateFace();
      }
    }

    // Live continuous hand movement animation
    if (showingClockMode) {
      // 1. Erase old hands by coloring over them in black
      drawClockHands(GC9A01A_BLACK, GC9A01A_BLACK, GC9A01A_BLACK);
      
      // 2. Refresh math calculation
      updateHandCoordinates();
      
      // 3. Draw hands in their classic colors
      drawClockHands(GC9A01A_WHITE, GC9A01A_WHITE, GC9A01A_RED); // Red seconds hand for that classic look
    }
  }
}

// Draw the traditional clock frame, ticks, and hour markings
void drawClockDial() {
  // Outer brass/gold aesthetic bezel ring
  tft.drawCircle(cX, cY, 118, 0xCE5F); 
  tft.drawCircle(cX, cY, 115, GC9A01A_WHITE); 
  
  // Traditional Hour Markers (12, 3, 6, 9)
  tft.setTextColor(GC9A01A_WHITE);
  tft.setTextSize(2);
  
  tft.setCursor(110, 12);  tft.print("12");
  tft.setCursor(200, 112); tft.print("3");
  tft.setCursor(113, 210); tft.print("6");
  tft.setCursor(30, 112);  tft.print("9");

  // Tiny subtle center pivot cap
  tft.fillCircle(cX, cY, 4, GC9A01A_WHITE);
}

// Math conversion: Translates angles into precise screen pixels (X, Y)
void updateHandCoordinates() {
  // Second hand angle (6 degrees per second)
  float sAngle = (seconds * 6) * 0.0174532925; 
  old_sX = cX + (sin(sAngle) * sLength);
  old_sY = cY - (cos(sAngle) * sLength);

  // Minute hand angle (6 degrees per minute)
  float mAngle = (minutes * 6) * 0.0174532925;
  old_mX = cX + (sin(mAngle) * mLength);
  old_mY = cY - (cos(mAngle) * mLength);

  // Hour hand angle (30 degrees per hour + slight adjust for current minutes)
  float hAngle = ((hours % 12) * 30 + minutes * 0.5) * 0.0174532925;
  old_hX = cX + (sin(hAngle) * hLength);
  old_hY = cY - (cos(hAngle) * hLength);
}

// Renders the actual line structures for the 3 pins
void drawClockHands(uint16_t hColor, uint16_t mColor, uint16_t sColor) {
  // Draw Minute pin
  tft.drawLine(cX, cY, old_mX, old_mY, mColor);
  
  // Draw Hour pin (doubled up lines to give it a thicker vintage look)
  tft.drawLine(cX, cY, old_hX, old_hY, hColor);
  tft.drawLine(cX+1, cY, old_hX, old_hY, hColor);
  tft.drawLine(cX, cY+1, old_hX, old_hY, hColor);

  // Draw Second pin (thin red tick hand)
  tft.drawLine(cX, cY, old_sX, old_sY, sColor);
  
  // Always keep the center cap cleanly on top of overlapping lines
  tft.fillCircle(cX, cY, 3, sColor);
}

// Clean layout for the Day & Date view frame
void drawDateFace() {
  tft.drawCircle(cX, cY, 115, 0xCE5F); // Keep matching gold accent frame

  tft.setCursor(65, 80);
  tft.setTextColor(GC9A01A_CYAN);
  tft.setTextSize(2);
  tft.print(dayOfWeek);
  
  tft.setCursor(55, 115);
  tft.setTextColor(GC9A01A_WHITE);
  tft.setTextSize(3);
  if (dayOfMonth < 10) tft.print("0");
  tft.print(dayOfMonth);
  tft.print(" ");
  tft.print(monthText);
  
  tft.setCursor(85, 155);
  tft.setTextColor(0x7BEF); // Vintage grey/silver year text
  tft.setTextSize(2);
  tft.print(year);
}