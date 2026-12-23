#include <Wire.h>
#include <U8g2lib.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);

// --------------------------------------------------
// Face states
// --------------------------------------------------
enum Expression {
  NORMAL,
  HAPPY,
  SLEEPY,
  SURPRISED,
  ANGRY
};

Expression currentFace = NORMAL;
Expression targetFace = NORMAL;

// Eye position
int eyeX = 0;
int targetEyeX = 0;

// Eye size
int eyeHeight = 22;
int targetEyeHeight = 22;

// Timing
unsigned long lastChange = 0;
unsigned long nextChange = 0;

unsigned long lastBlink = 0;
unsigned long nextBlink = 0;

bool blinking = false;

// --------------------------------------------------
// Draw eye
// --------------------------------------------------
void drawEye(int x, int y, int w, int h) {
  display.drawRBox(x, y, w, h, 5);
}

// --------------------------------------------------
// Draw face
// --------------------------------------------------
void drawFace() {

  display.clearBuffer();

  // Eye positions
  int leftX  = 22 + eyeX;
  int rightX = 76 + eyeX;

  int eyeY = 21;

  // -------------------------
  // Blinking
  // -------------------------
  if (blinking) {

    display.drawHLine(leftX, eyeY + 11, 25);
    display.drawHLine(rightX, eyeY + 11, 25);

  } 
  else {

    // -------------------------
    // NORMAL
    // -------------------------
    if (currentFace == NORMAL) {

      drawEye(leftX, eyeY, 25, eyeHeight);
      drawEye(rightX, eyeY, 25, eyeHeight);
    }

    // -------------------------
    // HAPPY
    // -------------------------
    else if (currentFace == HAPPY) {

      display.drawArc(leftX + 12, eyeY + 15, 12, 0, 180);
      display.drawArc(rightX + 12, eyeY + 15, 12, 0, 180);

    }

    // -------------------------
    // SLEEPY
    // -------------------------
    else if (currentFace == SLEEPY) {

      display.drawBox(leftX, eyeY + 9, 25, 6);
      display.drawBox(rightX, eyeY + 9, 25, 6);

    }

    // -------------------------
    // SURPRISED
    // -------------------------
    else if (currentFace == SURPRISED) {

      display.drawDisc(leftX + 12, eyeY + 11, 12);
      display.drawDisc(rightX + 12, eyeY + 11, 12);

    }

    // -------------------------
    // ANGRY
    // -------------------------
    else if (currentFace == ANGRY) {

      display.drawLine(leftX, eyeY, leftX + 25, eyeY + 7);
      display.drawLine(rightX, eyeY + 7, rightX + 25, eyeY);

      display.drawBox(leftX + 7, eyeY + 9, 12, 12);
      display.drawBox(rightX + 7, eyeY + 9, 12, 12);
    }
  }

  display.sendBuffer();
}

// --------------------------------------------------
// Smooth movement
// --------------------------------------------------
void smoothAnimation() {

  // Eye movement
  if (eyeX < targetEyeX)
    eyeX++;
  else if (eyeX > targetEyeX)
    eyeX--;

  // Eye size
  if (eyeHeight < targetEyeHeight)
    eyeHeight++;
  else if (eyeHeight > targetEyeHeight)
    eyeHeight--;

  // Draw
  drawFace();

  delay(15);
}

// --------------------------------------------------
// Random expression
// --------------------------------------------------
void randomExpression() {

  int r = random(0, 5);

  targetFace = (Expression)r;

  // Random eye direction
  int direction = random(0, 3);

  if (direction == 0)
    targetEyeX = -5;

  else if (direction == 1)
    targetEyeX = 5;

  else
    targetEyeX = 0;

  // Different eye sizes
  if (targetFace == SURPRISED)
    targetEyeHeight = 26;

  else if (targetFace == SLEEPY)
    targetEyeHeight = 10;

  else
    targetEyeHeight = 22;

  currentFace = targetFace;
}

// --------------------------------------------------
// Blink
// --------------------------------------------------
void handleBlink() {

  if (!blinking && millis() > nextBlink) {

    blinking = true;

    drawFace();

    delay(100);

    blinking = false;

    drawFace();

    // Random next blink
    nextBlink = millis() + random(2000, 5000);
  }
}

// --------------------------------------------------
// Setup
// --------------------------------------------------
void setup() {

  Wire.begin(8, 9);   // SDA, SCL

  display.begin();

  randomSeed(analogRead(0));

  nextChange = millis() + 3000;
  nextBlink = millis() + 2000;

  drawFace();
}

// --------------------------------------------------
// Main loop
// --------------------------------------------------
void loop() {

  // Random expression every few seconds
  if (millis() > nextChange) {

    randomExpression();

    nextChange = millis() + random(2500, 6000);
  }

  // Smooth animation
  smoothAnimation();

  // Blinking
  handleBlink();
}
