#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

// Hardware definition for standard FC-16 4-in-1 8x8 MAX7219 Matrix
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4        // 4 cascaded 8x8 modules = 32x8 display
#define CLK_PIN   13         // Hardware SPI SCK
#define DATA_PIN  11         // Hardware SPI MOSI
#define CS_PIN    10         // Chip Select (SS)

// Input Controls (Buttons & Potentiometer)
#define MODE_BTN_PIN   2     // Hardware Interrupt Pin (INT0) - Cycle Message/Effect
#define PAUSE_BTN_PIN  3     // Hardware Interrupt Pin (INT1) - Pause/Resume Scroll
#define SPEED_POT_PIN  A0    // Potentiometer to adjust scroll speed

// Initialize Parola Matrix Object (Hardware SPI)
MD_Parola matrix = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

// Buffer for Serial Message Input
#define BUF_SIZE 100
char curMessage[BUF_SIZE] = { "HELLO WORLD! WELCOME TO EMBEDDED SYSTEMS LAB" };
char newMessage[BUF_SIZE] = { "" };
bool newMessageAvailable = false;

// Interrupt-driven flags
volatile bool nextEffectFlag = false;
volatile bool isPaused = false;
volatile unsigned long lastModePress = 0;
volatile unsigned long lastPausePress = 0;

// Animation Effects List
textEffect_t effects[] = {
  PA_SCROLL_LEFT,
  PA_SCROLL_RIGHT,
  PA_SCROLL_UP,
  PA_FADE,
  PA_WIPE_CURSOR
};
uint8_t effectIndex = 0;
const uint8_t NUM_EFFECTS = sizeof(effects) / sizeof(effects[0]);

// Interrupt Service Routine: Change Scroll Effect
void handleModeButton() {
  unsigned long now = millis();
  if (now - lastModePress > 250) {
    nextEffectFlag = true;
    lastModePress = now;
  }
}

// Interrupt Service Routine: Pause / Resume
void handlePauseButton() {
  unsigned long now = millis();
  if (now - lastPausePress > 250) {
    isPaused = !isPaused;
    lastPausePress = now;
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(MODE_BTN_PIN, INPUT_PULLUP);
  pinMode(PAUSE_BTN_PIN, INPUT_PULLUP);
  pinMode(SPEED_POT_PIN, INPUT);

  attachInterrupt(digitalPinToInterrupt(MODE_BTN_PIN), handleModeButton, FALLING);
  attachInterrupt(digitalPinToInterrupt(PAUSE_BTN_PIN), handlePauseButton, FALLING);

  matrix.begin();
  matrix.setIntensity(5); // Brightness level 0-15 (balanced for USB/5V power)
  matrix.displayClear();
  matrix.displayText(curMessage, PA_CENTER, 50, 0, effects[effectIndex], effects[effectIndex]);

  Serial.println("STATUS: Programmable LED Matrix Display Ready");
  Serial.println("HELP: Type a message and press Enter, or send !B0-!B15 for brightness.");
}

void loop() {
  // 1. Read Serial Input from PC / Python Controller
  readSerial();

  // 2. Adjust Scroll Speed Dynamically via Potentiometer
  int potValue = analogRead(SPEED_POT_PIN);
  uint16_t scrollSpeed = map(potValue, 0, 1023, 20, 120); // 20ms (fast) to 120ms (slow)
  matrix.setSpeed(scrollSpeed);

  // 3. Handle Mode Change Interrupt
  if (nextEffectFlag) {
    nextEffectFlag = false;
    effectIndex = (effectIndex + 1) % NUM_EFFECTS;
    matrix.displayClear();
    matrix.displayText(curMessage, PA_CENTER, scrollSpeed, 0, effects[effectIndex], effects[effectIndex]);
    Serial.print("EFFECT_CHANGED:");
    Serial.println(effectIndex);
  }

  // 4. Update Display Animation (unless paused)
  if (!isPaused) {
    if (matrix.displayAnimate()) {
      if (newMessageAvailable) {
        strcpy(curMessage, newMessage);
        newMessageAvailable = false;
        Serial.print("DISPLAYING:");
        Serial.println(curMessage);
      }
      matrix.displayReset();
    }
  }
}

void readSerial() {
  static uint8_t putIndex = 0;

  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (putIndex > 0) {
        newMessage[putIndex] = '\0';
        putIndex = 0;

        // Check for brightness command e.g. !B8
        if (newMessage[0] == '!' && newMessage[1] == 'B') {
          int brightness = atoi(&newMessage[2]);
          brightness = constrain(brightness, 0, 15);
          matrix.setIntensity(brightness);
          Serial.print("BRIGHTNESS_SET:");
          Serial.println(brightness);
        } else {
          newMessageAvailable = true;
          matrix.displayClear();
          strcpy(curMessage, newMessage);
          matrix.displayText(curMessage, PA_CENTER, matrix.getSpeed(), 0, effects[effectIndex], effects[effectIndex]);
          Serial.print("DISPLAYING:");
          Serial.println(curMessage);
          newMessageAvailable = false;
        }
      }
    } else if (putIndex < BUF_SIZE - 1) {
      newMessage[putIndex++] = c;
    }
  }
}
