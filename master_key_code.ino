#include <Arduino.h>

#include "USB.h"
#include "USBHIDKeyboard.h"

#include <WiFi.h>

USBHIDKeyboard Keyboard;

const char* AP_SSID =
  "ESP32-S3-Keyboard";

const char* AP_PASSWORD =
  "ESP32Keyboard123";

WiFiServer WiFiServerKeyboard(3333);

WiFiClient PCClient;

enum OutputMode {

  MODE_WIFI,
  MODE_USB
};

OutputMode outputMode =
  MODE_WIFI;

volatile bool usbConnected =
  false;

// ============================================================
// UART COMMUNICATION
// ============================================================

HardwareSerial SlaveSerial(1);

#define UART_TX_PIN 43
#define UART_RX_PIN 44

#define PACKET_START 0xAA

// ============================================================
// 14 LETTER SENSOR PINS
// ============================================================

const uint8_t pins[14] = {

  15, 16, 17, 4, 5, 6, 1,
  2, 42, 40, 39, 38, 37, 41
};

// ============================================================
// LETTERS
// ============================================================

const char keys[14] = {

  't', 'g', 'b', 'y',
  'h', 'n', 'u', 'j',
  'm', 'i', 'k', 'o',
  'l', 'p'
};

bool lastState[14];

unsigned long lastChangeTime[14];

// ============================================================
// FUNCTION PINS
// ============================================================

#define ENTER_PIN      8
#define BACKSPACE_PIN 18
#define WINDOWS_PIN   7
#define SLASH_PIN     3

bool lastEnter =
  LOW;

bool lastBackspace =
  LOW;

bool lastWindows =
  LOW;

bool lastSlash =
  LOW;

// ============================================================
// NUMBER & SYMBOL PINS
// ============================================================

const uint8_t symbolPins[13] = {

  46, 9, 35, 45, 48, 21, 13,
  36, 10, 11, 47, 14, 12
};

const char symbolKeys[13] = {

  '9', '6', '7', '4', '1', '8', '5',
  '2', '3', '0', '-', '=', '.'
};

bool lastSymbolState[13];

unsigned long lastSymbolChangeTime[13];

// ============================================================
// DEBOUNCE
// ============================================================

const unsigned long debounceTime =
  30;

// ============================================================
// SLAVE PACKET RECEIVER
// ============================================================

uint8_t packetState = 0;

uint8_t packetType = 0;

uint8_t packetCode = 0;

uint8_t packetData = 0;

// ============================================================
// SLAVE KEY STATES
// ============================================================

bool ctrlPressed =
  false;

bool shiftPressed =
  false;

bool altPressed =
  false;

bool spacePressed =
  false;

bool upPressed =
  false;

bool leftPressed =
  false;

bool downPressed =
  false;

bool rightPressed =
  false;

// ============================================================
// USB EVENT CALLBACK
// ============================================================

void usbEventCallback(
  void *arg,
  esp_event_base_t event_base,
  int32_t event_id,
  void *event_data
) {

  if (
    event_base !=
    ARDUINO_USB_EVENTS
  ) {

    return;
  }

  switch (event_id) {

    case ARDUINO_USB_STARTED_EVENT:

      usbConnected =
        true;

      Serial.println(
        "USB CONNECTED"
      );

      Serial.println(
        "OUTPUT MODE: USB HID"
      );

      break;

    case ARDUINO_USB_STOPPED_EVENT:

      usbConnected =
        false;

      Serial.println(
        "USB DISCONNECTED"
      );

      Serial.println(
        "OUTPUT MODE: WIFI"
      );

      break;

    case ARDUINO_USB_SUSPEND_EVENT:

      Serial.println(
        "USB SUSPENDED"
      );

      break;

    case ARDUINO_USB_RESUME_EVENT:

      Serial.println(
        "USB RESUMED"
      );

      break;
  }
}

// ============================================================
// UPDATE OUTPUT MODE
// ============================================================

void updateOutputMode() {

  if (usbConnected) {

    outputMode =
      MODE_USB;
  }

  else {

    outputMode =
      MODE_WIFI;
  }
}

// ============================================================
// SEND WIFI PACKET
// ============================================================

void sendWiFiPacket(
  uint8_t type,
  uint8_t code,
  uint8_t state
) {

  if (
    !PCClient ||
    !PCClient.connected()
  ) {

    return;
  }

  uint8_t checksum =
    type ^
    code ^
    state;

  uint8_t packet[5];

  packet[0] =
    PACKET_START;

  packet[1] =
    type;

  packet[2] =
    code;

  packet[3] =
    state;

  packet[4] =
    checksum;

  PCClient.write(
    packet,
    5
  );
}

// ============================================================
// SEND WRITE
// ============================================================

void sendWrite(char key) {

  if (
    outputMode ==
    MODE_USB
  ) {

    Keyboard.write(
      key
    );
  }

  else {

    sendWiFiPacket(
      'W',
      (uint8_t)key,
      0
    );
  }
}

// ============================================================
// SEND PRESS
// ============================================================

void sendPress(
  uint8_t key
) {

  if (
    outputMode ==
    MODE_USB
  ) {

    Keyboard.press(
      key
    );
  }

  else {

    sendWiFiPacket(
      'P',
      key,
      1
    );
  }
}

// ============================================================
// SEND RELEASE
// ============================================================

void sendRelease(
  uint8_t key
) {

  if (
    outputMode ==
    MODE_USB
  ) {

    Keyboard.release(
      key
    );
  }

  else {

    sendWiFiPacket(
      'R',
      key,
      0
    );
  }
}

// ============================================================
// CONNECT PC THROUGH WIFI
// ============================================================

void checkWiFiClient() {

  if (
    PCClient &&
    PCClient.connected()
  ) {

    return;
  }

  WiFiClient newClient =
    WiFiServerKeyboard.available();

  if (newClient) {

    PCClient =
      newClient;

    Serial.println(
      "PC CONNECTED THROUGH WIFI"
    );
  }
}

// ============================================================
// RECEIVE SLAVE DATA
// ============================================================

void receiveSlaveData() {

  while (
    SlaveSerial.available()
  ) {

    uint8_t data =
      SlaveSerial.read();

    switch (packetState) {

      // ======================================================
      // WAIT FOR START
      // ======================================================

      case 0:

        if (
          data ==
          PACKET_START
        ) {

          packetState =
            1;
        }

        break;

      // ======================================================
      // PACKET TYPE
      // ======================================================

      case 1:

        packetType =
          data;

        packetState =
          2;

        break;

      // ======================================================
      // PACKET CODE
      // ======================================================

      case 2:

        packetCode =
          data;

        packetState =
          3;

        break;

      // ======================================================
      // PACKET DATA
      // ======================================================

      case 3:

        packetData =
          data;

        packetState =
          4;

        break;

      // ======================================================
      // CHECKSUM
      // ======================================================

      case 4:

        if (
          data ==
          (
            packetType ^
            packetCode ^
            packetData
          )
        ) {

          // ==================================================
          // UPDATE SLAVE KEY STATES
          // ==================================================

          if (
            packetType == 'P' ||
            packetType == 'R'
          ) {

            bool pressed =
              (
                packetType ==
                'P'
              );

            if (
              packetCode ==
              KEY_LEFT_CTRL
            ) {

              ctrlPressed =
                pressed;
            }

            else if (
              packetCode ==
              KEY_LEFT_SHIFT
            ) {

              shiftPressed =
                pressed;
            }

            else if (
              packetCode ==
              KEY_LEFT_ALT
            ) {

              altPressed =
                pressed;
            }

            else if (
              packetCode ==
              KEY_SPACE
            ) {

              spacePressed =
                pressed;
            }

            else if (
              packetCode ==
              KEY_UP_ARROW
            ) {

              upPressed =
                pressed;
            }

            else if (
              packetCode ==
              KEY_LEFT_ARROW
            ) {

              leftPressed =
                pressed;
            }

            else if (
              packetCode ==
              KEY_DOWN_ARROW
            ) {

              downPressed =
                pressed;
            }

            else if (
              packetCode ==
              KEY_RIGHT_ARROW
            ) {

              rightPressed =
                pressed;
            }
          }

          // ==================================================
          // FORWARD EVENT
          // ==================================================

          if (
            packetType == 'W'
          ) {

            sendWrite(
              (char)packetCode
            );
          }

          else if (
            packetType == 'P'
          ) {

            sendPress(
              packetCode
            );
          }

          else if (
            packetType == 'R'
          ) {

            sendRelease(
              packetCode
            );
          }
        }

        packetState =
          0;

        break;
    }
  }
}

// ============================================================
// SETUP
// ============================================================

void setup() {

  Serial.begin(
    115200
  );

  // ==========================================================
  // USB EVENT CALLBACK
  // ==========================================================

  USB.onEvent(
    usbEventCallback
  );

  // ==========================================================
  // UART
  // ==========================================================

  SlaveSerial.begin(
    115200,
    SERIAL_8N1,
    UART_RX_PIN,
    UART_TX_PIN
  );

  // ==========================================================
  // USB HID
  // ==========================================================

  Keyboard.begin();

  USB.begin();

  // ==========================================================
  // WIFI ACCESS POINT
  // ==========================================================

  WiFi.mode(
    WIFI_AP
  );

  WiFi.softAP(
    AP_SSID,
    AP_PASSWORD
  );

  WiFiServerKeyboard.begin();

  // ==========================================================
  // WIFI INFORMATION
  // ==========================================================

  Serial.println();
  Serial.println(
    "================================"
  );

  Serial.println(
    "ESP32-S3 DUAL USB + WIFI KEYBOARD"
  );

  Serial.println(
    "================================"
  );

  Serial.print(
    "WiFi SSID: "
  );

  Serial.println(
    AP_SSID
  );

  Serial.print(
    "WiFi PASSWORD: "
  );

  Serial.println(
    AP_PASSWORD
  );

  Serial.print(
    "WiFi IP: "
  );

  Serial.println(
    WiFi.softAPIP()
  );

  Serial.println(
    "TCP PORT: 3333"
  );

  Serial.println();

  // ==========================================================
  // 14 LETTERS
  // ==========================================================

  for (
    int i = 0;
    i < 14;
    i++
  ) {

    pinMode(
      pins[i],
      INPUT_PULLDOWN
    );

    lastState[i] =
      digitalRead(
        pins[i]
      );

    lastChangeTime[i] =
      0;
  }

  // ==========================================================
  // FUNCTION PINS
  // ==========================================================

  pinMode(
    ENTER_PIN,
    INPUT_PULLDOWN
  );

  pinMode(
    BACKSPACE_PIN,
    INPUT_PULLDOWN
  );

  pinMode(
    WINDOWS_PIN,
    INPUT_PULLDOWN
  );

  pinMode(
    SLASH_PIN,
    INPUT_PULLDOWN
  );

  lastEnter =
    digitalRead(
      ENTER_PIN
    );

  lastBackspace =
    digitalRead(
      BACKSPACE_PIN
    );

  lastWindows =
    digitalRead(
      WINDOWS_PIN
    );

  lastSlash =
    digitalRead(
      SLASH_PIN
    );

  // ==========================================================
  // NUMBER & SYMBOL PINS
  // ==========================================================

  for (
    int i = 0;
    i < 13;
    i++
  ) {

    pinMode(
      symbolPins[i],
      INPUT_PULLDOWN
    );

    lastSymbolState[i] =
      digitalRead(
        symbolPins[i]
      );

    lastSymbolChangeTime[i] =
      0;
  }

  // ==========================================================
  // INITIAL MODE
  // ==========================================================

  updateOutputMode();

  Serial.println(
    "MASTER READY"
  );

  Serial.println(
    "Waiting for USB or WiFi..."
  );
}

// ============================================================
// LOOP
// ============================================================

void loop() {

  // ==========================================================
  // UPDATE USB / WIFI MODE
  // ==========================================================

  updateOutputMode();

  // ==========================================================
  // WIFI
  // ==========================================================

  checkWiFiClient();

  // ==========================================================
  // RECEIVE SLAVE DATA
  // ==========================================================

  receiveSlaveData();

  // ==========================================================
  // 14 LETTERS
  // ==========================================================

  for (
    int i = 0;
    i < 14;
    i++
  ) {

    bool currentState =
      digitalRead(
        pins[i]
      );

    if (
      currentState !=
      lastState[i]
    ) {

      if (
        millis() -
        lastChangeTime[i]
        >= debounceTime
      ) {

        lastState[i] =
          currentState;

        lastChangeTime[i] =
          millis();

        if (
          currentState ==
          HIGH
        ) {

          sendWrite(
            keys[i]
          );
        }
      }
    }
  }

  // ==========================================================
  // ENTER
  // ==========================================================

  bool enterState =
    digitalRead(
      ENTER_PIN
    );

  if (
    enterState !=
    lastEnter
  ) {

    if (
      enterState ==
      HIGH
    ) {

      sendPress(
        KEY_RETURN
      );
    }

    else {

      sendRelease(
        KEY_RETURN
      );
    }

    lastEnter =
      enterState;
  }

  // ==========================================================
  // BACKSPACE
  // ==========================================================

  bool backspaceState =
    digitalRead(
      BACKSPACE_PIN
    );

  if (
    backspaceState !=
    lastBackspace
  ) {

    if (
      backspaceState ==
      HIGH
    ) {

      sendPress(
        KEY_BACKSPACE
      );
    }

    else {

      sendRelease(
        KEY_BACKSPACE
      );
    }

    lastBackspace =
      backspaceState;
  }

  // ==========================================================
  // WINDOWS KEY
  // ==========================================================

  bool windowsState =
    digitalRead(
      WINDOWS_PIN
    );

  if (
    windowsState ==
    HIGH &&
    lastWindows ==
    LOW
  ) {

    // IMPORTANT:
    // Do NOT use sendWrite() for KEY_LEFT_GUI.
    // Send a real press + release event.

    sendPress(
      KEY_LEFT_GUI
    );

    sendRelease(
      KEY_LEFT_GUI
    );
  }

  lastWindows =
    windowsState;

  // ==========================================================
  // GPIO 3 → / OR *
  // ==========================================================

  bool slashState =
    digitalRead(
      SLASH_PIN
    );

  if (
    slashState ==
    HIGH &&
    lastSlash ==
    LOW
  ) {

    if (
      shiftPressed
    ) {

      sendWrite(
        '*'
      );
    }

    else {

      sendWrite(
        '/'
      );
    }
  }

  lastSlash =
    slashState;

  // ==========================================================
  // NUMBERS & SYMBOLS
  // ==========================================================

  for (
    int i = 0;
    i < 13;
    i++
  ) {

    bool currentState =
      digitalRead(
        symbolPins[i]
      );

    if (
      currentState !=
      lastSymbolState[i]
    ) {

      if (
        millis() -
        lastSymbolChangeTime[i]
        >= debounceTime
      ) {

        lastSymbolState[i] =
          currentState;

        lastSymbolChangeTime[i] =
          millis();

        if (
          currentState ==
          HIGH
        ) {

          sendWrite(
            symbolKeys[i]
          );
        }
      }
    }
  }

  delay(5);
}