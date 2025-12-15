#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

// ===== PIN MAPPING =====
const int RED_PIN   = 11;
const int GREEN_PIN = 10;
const int BLUE_PIN  = 9;

// ===== BUTTON =====
const int BUTTON_PIN = 8;

String dispColor = "";
int dispR = 0, dispG = 0, dispB = 0;
int dispH = 0, dispS = 0, dispV = 0;

// ===== PAGE STATE =====
enum Page {
  PAGE_MAIN = 0,
  PAGE_HSV  = 1,
  PAGE_HISTORY = 2
};


Page currentPage = PAGE_MAIN;
const int NUM_PAGES = 3;
bool lastButtonState = HIGH;

// ===== LED MODE BUTTON =====
const int MODE_BUTTON_PIN = 12;
bool lastModeButtonState = HIGH;

// ===== LED MODES =====
enum LedMode {
  MODE_VISION = 0,
  MODE_RAINBOW = 1,
  MODE_GATOR = 2
};

LedMode ledMode = MODE_VISION;
const int NUM_LED_MODES = 3;

// ===== TIMING =====
unsigned long lastAnimUpdate = 0;
const unsigned long ANIM_INTERVAL = 20; // ms FOR RAINBOW ANIM
int animStep = 0;





// ===== LAST RECEIVED VALUES =====
String currentColor = "";
String lastColor = "";
int r = 0, g = 0, b = 0;
int h = 0, s = 0, v = 0;



const int HISTORY_LEN = 16;
char historyRow[HISTORY_LEN + 1]; // +1 for null terminator

unsigned long lastHistoryUpdate = 0;
const unsigned long HISTORY_INTERVAL = 400; // ms



// ===== FUNCTION PROTOTYPES =====
// ===== LCD =====
void drawLCD();
void handleButton();        // page button

// ===== LED =====
void setColor(int r, int g, int b);
void setPresetColor(String color);

// ===== LED MODE BUTTON =====
void handleLedModeButton();
void updateLed();

// ===== LED ANIMATIONS =====
void rainbowStep();
void gatorStep();

// ===== HISTORY =====
void updateHistory();
char colorAbbrev(String c);



void setColor(int r, int g, int b) {
  r = constrain(r, 0, 255);
  g = constrain(g, 0, 255);
  b = constrain(b, 0, 255);

  analogWrite(RED_PIN, r);
  analogWrite(GREEN_PIN, g);
  analogWrite(BLUE_PIN, b);
}

void setup() {
  Serial.begin(9600);

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(MODE_BUTTON_PIN, INPUT_PULLUP);


  lcd.begin(16, 2);
  lcd.print("Color Detector");
  lcd.setCursor(0, 1);
  lcd.print("Waiting...");

  for (int i = 0; i < HISTORY_LEN; i++) {
  historyRow[i] = ' ';
  }
  historyRow[HISTORY_LEN] = '\0';

}

void loop() {

  handleButton();          // LCD page button
  handleLedModeButton();  // LED mode button
  updateLed();
  if (currentColor.length() > 0) {
  updateHistory();
  }


  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();

    // Expected: color,r,g,b,h,s,v
    int c1 = line.indexOf(',');
    int c2 = line.indexOf(',', c1 + 1);
    int c3 = line.indexOf(',', c2 + 1);
    int c4 = line.indexOf(',', c3 + 1);
    int c5 = line.indexOf(',', c4 + 1);
    int c6 = line.indexOf(',', c5 + 1);

    if (c1 > 0 && c6 > c5) {
      currentColor = line.substring(0, c1);
      r = line.substring(c1 + 1, c2).toInt();
      g = line.substring(c2 + 1, c3).toInt();
      b = line.substring(c3 + 1, c4).toInt();
      h = line.substring(c4 + 1, c5).toInt();
      s = line.substring(c5 + 1, c6).toInt();
      v = line.substring(c6 + 1).toInt();

    // r = constrain(r, 0, 255);
    // g = constrain(g, 0, 255);
    // b = constrain(b, 0, 255);

      if (currentColor != lastColor) {
      lastColor = currentColor;

      if (ledMode == MODE_VISION) {
        setPresetColor(currentColor);
      }
    }
    
    // Vision mode drives display state
    if (ledMode == MODE_VISION) 
    {
      dispColor = currentColor;
      dispR = r;
      dispG = g;
      dispB = b;
      dispH = h;
      dispS = s;
      dispV = v;
    }
      
      drawLCD();

  }
 }
}

void drawLCD() {
  lcd.clear();

  switch (currentPage) {

    case PAGE_MAIN:
      lcd.setCursor(0, 0);
      lcd.print("Color:");
      // lcd.print(currentColor);
      lcd.print(dispColor);

      lcd.setCursor(0, 1);
      lcd.print("RGB:");
      lcd.print(dispR);
      lcd.print(" ");
      lcd.print(dispG);
      lcd.print(" ");
      lcd.print(dispB);

      lcd.setCursor(12, 0);
      if (ledMode == MODE_VISION) lcd.print("VIS");
      else if (ledMode == MODE_RAINBOW) lcd.print("RNB");
      else if (ledMode == MODE_GATOR) lcd.print("GTR");

      break;

    case PAGE_HSV:
      lcd.setCursor(0, 0);
      lcd.print(currentColor);

      lcd.setCursor(0, 1);
      lcd.print("H:");
      lcd.print(h);
      lcd.print(" S:");
      lcd.print(s);
      lcd.print(" V:");
      lcd.print(v);

      lcd.setCursor(12, 0);
      if (ledMode == MODE_VISION) lcd.print("VIS");
      else if (ledMode == MODE_RAINBOW) lcd.print("RNB");
      else if (ledMode == MODE_GATOR) lcd.print("GTR");

      break;

    case PAGE_HISTORY:
      lcd.setCursor(0, 0);
      lcd.print("History:");

      lcd.setCursor(0, 1);
      lcd.print(historyRow);

      lcd.setCursor(12, 0);
      if (ledMode == MODE_VISION) lcd.print("VIS");
      else if (ledMode == MODE_RAINBOW) lcd.print("RNB");
      else if (ledMode == MODE_GATOR) lcd.print("GTR");

      break;

  }
}

void handleButton() {
  bool buttonState = digitalRead(BUTTON_PIN);

  if (lastButtonState == HIGH && buttonState == LOW) {
    currentPage = (Page)((currentPage + 1) % NUM_PAGES);
    drawLCD();
    delay(200); // debounce
  }

  lastButtonState = buttonState;
}

void setPresetColor(String color) {
  if (color == "red") {
    setColor(255, 0, 0);
  }
  else if (color == "orange") {
    setColor(255, 50, 0);
  }
  else if (color == "yellow") {
    setColor(255, 200, 0);
  }
  else if (color == "green") {
    setColor(0, 180, 0);
  }
  else if (color == "cyan") {
    setColor(0, 160, 160);
  }
  else if (color == "blue") {
    setColor(0, 0, 255);
  }
  else if (color == "purple") {
    setColor(120, 0, 255);
  }
  else if (color == "pink") {
    setColor(255, 0, 120);
  }
  else if (color == "white") {
    setColor(180, 180, 180);
  }
  else if (color == "black") {
    setColor(0, 0, 0);
  }
}

char colorAbbrev(String c) {
  if (c == "red") return 'R';
  if (c == "orange") return 'O';
  if (c == "yellow") return 'Y';
  if (c == "green") return 'G';
  if (c == "cyan") return 'C';
  if (c == "blue") return 'B';
  if (c == "purple") return 'P';
  if (c == "pink") return 'K';   // avoid conflict with purple
  if (c == "white") return 'W';
  if (c == "black") return 'X';
  return '?';
}

void updateHistory() {
  if (millis() - lastHistoryUpdate >= HISTORY_INTERVAL) {
    lastHistoryUpdate = millis();

    // shift left
    for (int i = 0; i < HISTORY_LEN - 1; i++) {
      historyRow[i] = historyRow[i + 1];
    }

    // append newest color
    historyRow[HISTORY_LEN - 1] = colorAbbrev(dispColor);
  }
}


void handleLedModeButton() {
  bool state = digitalRead(MODE_BUTTON_PIN);

  if (lastModeButtonState == HIGH && state == LOW) {
    ledMode = (LedMode)((ledMode + 1) % NUM_LED_MODES);
    animStep = 0;  // reset animations
    delay(200);    // debounce
  }

  lastModeButtonState = state;
}


void updateLed() {
  switch (ledMode) {

    // ===== MODE 0: Vision =====
    case MODE_VISION:
      // LED is already set when color changes
      break;

    // ===== MODE 1: Rainbow =====
    case MODE_RAINBOW:
      if (millis() - lastAnimUpdate > ANIM_INTERVAL) {
        lastAnimUpdate = millis();
        rainbowStep();
      }
      break;

    // ===== MODE 2: Gator =====
    case MODE_GATOR:
      if (millis() - lastAnimUpdate > 400) {
        lastAnimUpdate = millis();
        gatorStep();
      }
      break;
  }
}



// void rainbowStep() {
//   static int phase = 0;  // 0..5
//   static int val = 0;    // 0..255

//   switch (phase) {
//     case 0: setColor(255, val, 0); break;          // red -> yellow
//     case 1: setColor(255 - val, 255, 0); break;    // yellow -> green
//     case 2: setColor(0, 255, val); break;          // green -> cyan
//     case 3: setColor(0, 255 - val, 255); break;    // cyan -> blue
//     case 4: setColor(val, 0, 255); break;          // blue -> magenta
//     case 5: setColor(255, 0, 255 - val); break;    // magenta -> red
//   }

//   val++;
//   if (val > 255) {
//     val = 0;
//     phase = (phase + 1) % 6;
//   }
// }

void rainbowStep() {
  static int phase = 0;
  static int val = 0;

  switch (phase) {
    case 0: dispR = 255; dispG = val; dispB = 0; dispColor = "red"; break;
    case 1: dispR = 255 - val; dispG = 255; dispB = 0; dispColor = "yellow"; break;
    case 2: dispR = 0; dispG = 255; dispB = val; dispColor = "green"; break;
    case 3: dispR = 0; dispG = 255 - val; dispB = 255; dispColor = "cyan"; break;
    case 4: dispR = val; dispG = 0; dispB = 255; dispColor = "blue"; break;
    case 5: dispR = 255; dispG = 0; dispB = 255 - val; dispColor = "purple"; break;
  }

  setColor(dispR, dispG, dispB);

  // Fake HSV (for display consistency)
  dispH = phase * 30;
  dispS = 255;
  dispV = 255;

  val++;
  if (val > 255) {
    val = 0;
    phase = (phase + 1) % 6;
  }
}



// void gatorStep() {
//   int phase = animStep % 3;

//   if (phase == 0) {
//     setColor(0, 0, 255);       // blue
//   }
//   else if (phase == 1) {
//     setColor(255, 30, 0);      // orange
//   }
//   else {
//     setColor(0, 180, 0);       // green
//   }

//   animStep++;
// }

void gatorStep() {
  int phase = animStep % 3;

  if (phase == 0) {
    dispColor = "blue";
    dispR = 0; dispG = 0; dispB = 255;   // blue
    // dispH = 120;
  }
  else if (phase == 1) {
    dispColor = "orange";
    dispR = 255; dispG = 30; dispB = 0;  // orange
    // dispH = 20;
  }
  else {
    dispColor = "green";
    dispR = 0; dispG = 180; dispB = 0;   // green
    // dispH = 60;
  }

  // dispS = 255;
  // dispV = 255;

  setColor(dispR, dispG, dispB);
  animStep++;
}





