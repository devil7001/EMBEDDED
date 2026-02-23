#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <math.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

#define SCREEN_W 128
#define SCREEN_H 64
#define STEPS 160

int xPoints[STEPS];
int yPoints[STEPS];

void setup() {
  Wire.begin(21, 22);
  u8g2.begin();
}

void loop() {

  const char* line1 = "Grounded w/o you,";
  const char* line2 = "BE MY 5V?";

  int cx = SCREEN_W / 2;
  int cy = 44;
  float scale = 0.75;

  // ---- Generate heart points ----
  for (int i = 0; i < STEPS; i++) {
    float t = (2 * PI * i) / STEPS;

    float x = 16 * pow(sin(t), 3);
    float y = 13 * cos(t) - 5 * cos(2*t)
              - 2 * cos(3*t) - cos(4*t);

    xPoints[i] = cx + x * scale;
    yPoints[i] = cy - y * scale;
  }

  // ---- Show text first ----
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tr);

  int x1 = (SCREEN_W - u8g2.getStrWidth(line1)) / 2;
  int x2 = (SCREEN_W - u8g2.getStrWidth(line2)) / 2;

  u8g2.drawStr(x1, 14, line1);
  u8g2.sendBuffer();
  delay(700);

  u8g2.drawStr(x2, 28, line2);
  u8g2.sendBuffer();
  delay(700);

  // ---- Animate heart outline (1 second) ----
  for (int i = 1; i < STEPS; i++) {

    u8g2.clearBuffer();

    u8g2.drawStr(x1, 14, line1);
    u8g2.drawStr(x2, 28, line2);

    for (int j = 1; j <= i; j++) {
      u8g2.drawLine(xPoints[j-1], yPoints[j-1],
                    xPoints[j], yPoints[j]);
    }

    u8g2.sendBuffer();
    delay(1000 / STEPS);
  }

  // ---- FILLED HEART (correct method) ----
  u8g2.clearBuffer();

  u8g2.drawStr(x1, 14, line1);
  u8g2.drawStr(x2, 28, line2);

  // Fill using vertical lines
  for (int x = 0; x < SCREEN_W; x++) {
    int top = 100, bottom = -1;

    for (int i = 0; i < STEPS; i++) {
      if (abs(xPoints[i] - x) < 2) {
        if (yPoints[i] < top) top = yPoints[i];
        if (yPoints[i] > bottom) bottom = yPoints[i];
      }
    }

    if (bottom > top) {
      u8g2.drawVLine(x, top, bottom - top);
    }
  }

  u8g2.sendBuffer();

  delay(3000);
}