#include "USB.h"
#include "USBHIDKeyboard.h"

USBHIDKeyboard Keyboard;

// ================================
// UART COMMUNICATION
// ================================

HardwareSerial SlaveSerial(1);

#define UART_TX_PIN 43
#define UART_RX_PIN 44

#define PACKET_START 0xAA

// ================================
// 12 LETTER SENSOR PINS
// ================================

const uint8_t pins[12] = {
  15, 16, 17, 4, 5, 6,
  1, 2, 42, 40, 39, 38
};

// ================================
// LETTERS
// ================================

const char keys[12] = {
  'q', 'a', 'z', 'w',
  's', 'x', 'e', 'd',
  'c', 'r', 'f', 'v'
};

// ================================
// SENSOR STATES
// ================================

bool stableState[12];
bool lastReading[12];

unsigned long lastChangeTime[12];

const unsigned long debounceTime = 40;

// ================================
// FUNCTION PINS
// ================================

#define CTRL_PIN       18

#define SHIFT1_PIN     7
#define SHIFT2_PIN     3

#define CAPSLOCK_PIN   41
#define ALT_PIN        37
#define SPACE_PIN      36

#define TAB_PIN        47
#define ESC_PIN        14

// ================================
// ARROW PINS
// ================================

#define UP_PIN          10
#define LEFT_PIN        11
#define DOWN_PIN        12
#define RIGHT_PIN       13

// ================================
// SYMBOL PINS
// ================================

#define BACKSLASH_PIN    46
#define SLASH_PIN        9
#define LEFTBRACKET_PIN  35
#define SEMICOLON_PIN    45
#define COMMA_PIN        48
#define RIGHTBRACKET_PIN 21
#define APOSTROPHE_PIN   8
#define PERIOD_PIN       19

// ================================
// FUNCTION STATES
// ================================

bool lastCtrlState = LOW;
bool lastShiftState = LOW;
bool lastAltState = LOW;
bool lastSpaceState = LOW;

bool lastCapsState = LOW;
bool lastTabState = LOW;
bool lastEscState = LOW;

// ================================
// ARROW STATES
// ================================

bool lastUpState = LOW;
bool lastLeftState = LOW;
bool lastDownState = LOW;
bool lastRightState = LOW;

// ================================
// SYMBOL STATES
// ================================

bool lastBackslashState = LOW;
bool lastSlashState = LOW;
bool lastLeftBracketState = LOW;
bool lastSemicolonState = LOW;
bool lastCommaState = LOW;
bool lastRightBracketState = LOW;
bool lastApostropheState = LOW;
bool lastPeriodState = LOW;

// ================================
// SEND PACKET
// ================================

void sendPacket(uint8_t type, uint8_t code, uint8_t state) {

  uint8_t checksum = type ^ code ^ state;

  SlaveSerial.write(PACKET_START);
  SlaveSerial.write(type);
  SlaveSerial.write(code);
  SlaveSerial.write(state);
  SlaveSerial.write(checksum);
}

// ================================
// WRITE KEY
// ================================

void sendWrite(char key) {

  sendPacket(
    'W',
    (uint8_t)key,
    0
  );
}

// ================================
// PRESS KEY
// ================================

void sendPress(uint8_t key) {

  sendPacket(
    'P',
    key,
    1
  );
}

// ================================
// RELEASE KEY
// ================================

void sendRelease(uint8_t key) {

  sendPacket(
    'R',
    key,
    0
  );
}

// ================================
// SETUP
// ================================

void setup() {

  // ================================
  // UART
  // ================================

  SlaveSerial.begin(
    115200,
    SERIAL_8N1,
    UART_RX_PIN,
    UART_TX_PIN
  );

  // ================================
  // 12 LETTERS
  // ================================

  for (int i = 0; i < 12; i++) {

    pinMode(
      pins[i],
      INPUT
    );

    bool state = digitalRead(
      pins[i]
    );

    stableState[i] = state;
    lastReading[i] = state;

    lastChangeTime[i] = millis();
  }

  // ================================
  // FUNCTION PINS
  // ================================

  pinMode(CTRL_PIN, INPUT);

  pinMode(SHIFT1_PIN, INPUT);
  pinMode(SHIFT2_PIN, INPUT);

  pinMode(CAPSLOCK_PIN, INPUT);
  pinMode(ALT_PIN, INPUT);
  pinMode(SPACE_PIN, INPUT);

  pinMode(TAB_PIN, INPUT);
  pinMode(ESC_PIN, INPUT);

  // ================================
  // ARROW PINS
  // ================================

  pinMode(UP_PIN, INPUT);
  pinMode(LEFT_PIN, INPUT);
  pinMode(DOWN_PIN, INPUT);
  pinMode(RIGHT_PIN, INPUT);

  // ================================
  // SYMBOL PINS
  // ================================

  pinMode(BACKSLASH_PIN, INPUT);
  pinMode(SLASH_PIN, INPUT);
  pinMode(LEFTBRACKET_PIN, INPUT);
  pinMode(SEMICOLON_PIN, INPUT);
  pinMode(COMMA_PIN, INPUT);
  pinMode(RIGHTBRACKET_PIN, INPUT);
  pinMode(APOSTROPHE_PIN, INPUT);
  pinMode(PERIOD_PIN, INPUT);

  // ================================
  // INITIAL STATES
  // ================================

  lastCtrlState =
    digitalRead(CTRL_PIN);

  bool shift1 =
    digitalRead(SHIFT1_PIN);

  bool shift2 =
    digitalRead(SHIFT2_PIN);

  lastShiftState =
    (shift1 || shift2);

  lastAltState =
    digitalRead(ALT_PIN);

  lastSpaceState =
    digitalRead(SPACE_PIN);

  lastCapsState =
    digitalRead(CAPSLOCK_PIN);

  lastTabState =
    digitalRead(TAB_PIN);

  lastEscState =
    digitalRead(ESC_PIN);

  lastUpState =
    digitalRead(UP_PIN);

  lastLeftState =
    digitalRead(LEFT_PIN);

  lastDownState =
    digitalRead(DOWN_PIN);

  lastRightState =
    digitalRead(RIGHT_PIN);
}

// ================================
// LOOP
// ================================

void loop() {

  // ==========================================================
  // CTRL
  // ==========================================================

  bool ctrlState =
    digitalRead(CTRL_PIN);

  if (ctrlState != lastCtrlState) {

    if (ctrlState == HIGH) {

      sendPress(KEY_LEFT_CTRL);
    }

    else {

      sendRelease(KEY_LEFT_CTRL);
    }

    lastCtrlState =
      ctrlState;
  }

  // ==========================================================
  // SHIFT 1 + SHIFT 2
  // ==========================================================

  bool shift1 =
    digitalRead(SHIFT1_PIN);

  bool shift2 =
    digitalRead(SHIFT2_PIN);

  bool shiftState =
    (shift1 == HIGH || shift2 == HIGH);

  if (shiftState != lastShiftState) {

    if (shiftState) {

      sendPress(KEY_LEFT_SHIFT);
    }

    else {

      sendRelease(KEY_LEFT_SHIFT);
    }

    lastShiftState =
      shiftState;
  }

  // ==========================================================
  // ALT
  // ==========================================================

  bool altState =
    digitalRead(ALT_PIN);

  if (altState != lastAltState) {

    if (altState == HIGH) {

      sendPress(KEY_LEFT_ALT);
    }

    else {

      sendRelease(KEY_LEFT_ALT);
    }

    lastAltState =
      altState;
  }

  // ==========================================================
  // CAPS LOCK
  // ==========================================================

  bool capsState =
    digitalRead(CAPSLOCK_PIN);

  if (
    capsState == HIGH &&
    lastCapsState == LOW
  ) {

    sendPress(KEY_CAPS_LOCK);
    sendRelease(KEY_CAPS_LOCK);
  }

  lastCapsState =
    capsState;

  // ==========================================================
  // SPACE
  // ==========================================================

  bool spaceState =
    digitalRead(SPACE_PIN);

  if (spaceState != lastSpaceState) {

    if (spaceState == HIGH) {

      sendPress(KEY_SPACE);
    }

    else {

      sendRelease(KEY_SPACE);
    }

    lastSpaceState =
      spaceState;
  }

  // ==========================================================
  // TAB
  // ==========================================================

  bool tabState =
    digitalRead(TAB_PIN);

  if (
    tabState == HIGH &&
    lastTabState == LOW
  ) {

    sendPress(KEY_TAB);
    sendRelease(KEY_TAB);
  }

  lastTabState =
    tabState;

  // ==========================================================
  // ESC
  // ==========================================================

  bool escState =
    digitalRead(ESC_PIN);

  if (
    escState == HIGH &&
    lastEscState == LOW
  ) {

    sendPress(KEY_ESC);
    sendRelease(KEY_ESC);
  }

  lastEscState =
    escState;

  // ==========================================================
  // ARROW UP
  // ==========================================================

  bool upState =
    digitalRead(UP_PIN);

  if (upState != lastUpState) {

    if (upState == HIGH) {

      sendPress(KEY_UP_ARROW);
    }

    else {

      sendRelease(KEY_UP_ARROW);
    }

    lastUpState =
      upState;
  }

  // ==========================================================
  // ARROW LEFT
  // ==========================================================

  bool leftState =
    digitalRead(LEFT_PIN);

  if (leftState != lastLeftState) {

    if (leftState == HIGH) {

      sendPress(KEY_LEFT_ARROW);
    }

    else {

      sendRelease(KEY_LEFT_ARROW);
    }

    lastLeftState =
      leftState;
  }

  // ==========================================================
  // ARROW DOWN
  // ==========================================================

  bool downState =
    digitalRead(DOWN_PIN);

  if (downState != lastDownState) {

    if (downState == HIGH) {

      sendPress(KEY_DOWN_ARROW);
    }

    else {

      sendRelease(KEY_DOWN_ARROW);
    }

    lastDownState =
      downState;
  }

  // ==========================================================
  // ARROW RIGHT
  // ==========================================================

  bool rightState =
    digitalRead(RIGHT_PIN);

  if (rightState != lastRightState) {

    if (rightState == HIGH) {

      sendPress(KEY_RIGHT_ARROW);
    }

    else {

      sendRelease(KEY_RIGHT_ARROW);
    }

    lastRightState =
      rightState;
  }

  // ==========================================================
  // BACKSLASH / PIPE
  // ==========================================================

  bool backslashState =
    digitalRead(BACKSLASH_PIN);

  if (
    backslashState == HIGH &&
    lastBackslashState == LOW
  ) {

    if (shiftState) {

      sendWrite('|');
    }

    else {

      sendWrite('\\');
    }
  }

  lastBackslashState =
    backslashState;

  // ==========================================================
  // SLASH / QUESTION
  // ==========================================================

  bool slashState =
    digitalRead(SLASH_PIN);

  if (
    slashState == HIGH &&
    lastSlashState == LOW
  ) {

    if (shiftState) {

      sendWrite('?');
    }

    else {

      sendWrite('/');
    }
  }

  lastSlashState =
    slashState;

  // ==========================================================
  // LEFT BRACKET / LEFT BRACE
  // ==========================================================

  bool leftBracketState =
    digitalRead(LEFTBRACKET_PIN);

  if (
    leftBracketState == HIGH &&
    lastLeftBracketState == LOW
  ) {

    if (shiftState) {

      sendWrite('{');
    }

    else {

      sendWrite('[');
    }
  }

  lastLeftBracketState =
    leftBracketState;

  // ==========================================================
  // SEMICOLON / COLON
  // ==========================================================

  bool semicolonState =
    digitalRead(SEMICOLON_PIN);

  if (
    semicolonState == HIGH &&
    lastSemicolonState == LOW
  ) {

    if (shiftState) {

      sendWrite(':');
    }

    else {

      sendWrite(';');
    }
  }

  lastSemicolonState =
    semicolonState;

  // ==========================================================
  // COMMA / LESS THAN
  // ==========================================================

  bool commaState =
    digitalRead(COMMA_PIN);

  if (
    commaState == HIGH &&
    lastCommaState == LOW
  ) {

    if (shiftState) {

      sendWrite('<');
    }

    else {

      sendWrite(',');
    }
  }

  lastCommaState =
    commaState;

  // ==========================================================
  // RIGHT BRACKET / RIGHT BRACE
  // ==========================================================

  bool rightBracketState =
    digitalRead(RIGHTBRACKET_PIN);

  if (
    rightBracketState == HIGH &&
    lastRightBracketState == LOW
  ) {

    if (shiftState) {

      sendWrite('}');
    }

    else {

      sendWrite(']');
    }
  }

  lastRightBracketState =
    rightBracketState;

  // ==========================================================
  // APOSTROPHE / QUOTE
  // ==========================================================

  bool apostropheState =
    digitalRead(APOSTROPHE_PIN);

  if (
    apostropheState == HIGH &&
    lastApostropheState == LOW
  ) {

    if (shiftState) {

      sendWrite('"');
    }

    else {

      sendWrite('\'');
    }
  }

  lastApostropheState =
    apostropheState;

  // ==========================================================
  // PERIOD / GREATER THAN
  // ==========================================================

  bool periodState =
    digitalRead(PERIOD_PIN);

  if (
    periodState == HIGH &&
    lastPeriodState == LOW
  ) {

    if (shiftState) {

      sendWrite('>');
    }

    else {

      sendWrite('.');
    }
  }

  lastPeriodState =
    periodState;

  // ==========================================================
  // 12 LETTER SENSORS
  // ==========================================================

  for (int i = 0; i < 12; i++) {

    bool reading =
      digitalRead(pins[i]);

    if (reading != lastReading[i]) {

      lastChangeTime[i] =
        millis();

      lastReading[i] =
        reading;
    }

    if (
      millis() -
      lastChangeTime[i]
      >= debounceTime
    ) {

      if (
        reading !=
        stableState[i]
      ) {

        stableState[i] =
          reading;

        if (
          stableState[i] ==
          HIGH
        ) {

          sendWrite(
            keys[i]
          );
        }
      }
    }
  }

  delay(5);
}