#include <bluefruit.h>

// Hardware: switch between D0 and GND.
constexpr uint8_t BUTTON_PIN = D0;

// USB HID Usage Tables: Keyboard / and ? is usage ID 0x38.
constexpr uint8_t HID_USAGE_SLASH = 0x38;

// HID keyboard modifier bits: Left Ctrl = bit 0, Left Shift = bit 1.
constexpr uint8_t MODIFIER_CTRL_SHIFT = 0x03;

constexpr uint32_t DEBOUNCE_MS = 25;
constexpr uint32_t POLL_INTERVAL_MS = 10;

BLEDis deviceInfo;
BLEHidAdafruit bleHid;

bool lastRawState = HIGH;
bool stableState = HIGH;
uint32_t rawStateChangedAt = 0;

void startAdvertising() {
  Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
  Bluefruit.Advertising.addTxPower();
  Bluefruit.Advertising.addAppearance(BLE_APPEARANCE_HID_KEYBOARD);
  Bluefruit.Advertising.addService(bleHid);

  // Put the complete device name in the scan response packet.
  Bluefruit.ScanResponse.addName();

  Bluefruit.Advertising.restartOnDisconnect(true);

  // Advertise quickly for 30 seconds, then once per second to save power.
  // Units are 0.625 ms: 32 = 20 ms, 1600 = 1000 ms.
  Bluefruit.Advertising.setInterval(32, 1600);
  Bluefruit.Advertising.setFastTimeout(30);
  Bluefruit.Advertising.start(0);  // Keep advertising until connected.
}

void pressCtrlShiftSlash() {
  uint8_t keys[6] = {HID_USAGE_SLASH, 0, 0, 0, 0, 0};
  bleHid.keyboardReport(MODIFIER_CTRL_SHIFT, keys);
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  lastRawState = digitalRead(BUTTON_PIN);
  stableState = lastRawState;
  rawStateChangedAt = millis();

  // One BLE peripheral connection and no central-role connections.
  Bluefruit.begin(1, 0);
  Bluefruit.setName("Wispr Button");
  Bluefruit.setTxPower(-4);       // Good desk-range signal with lower radio power.
  Bluefruit.autoConnLed(false);   // Do not spend battery on a connection LED.

  deviceInfo.setManufacturer("Seeed Studio");
  deviceInfo.setModel("XIAO nRF52840");
  deviceInfo.begin();

  bleHid.begin();

  // BLEHidAdafruit defaults to 11.25-15 ms. A 30-50 ms preference is still
  // responsive for one button and reduces connected radio wakeups.
  Bluefruit.Periph.setConnInterval(24, 40);

  startAdvertising();
}

void loop() {
  const bool rawState = digitalRead(BUTTON_PIN);
  const uint32_t now = millis();

  if (rawState != lastRawState) {
    lastRawState = rawState;
    rawStateChangedAt = now;
  }

  // Accept a change only after it remains unchanged for the debounce period.
  if (rawState != stableState &&
      static_cast<uint32_t>(now - rawStateChangedAt) >= DEBOUNCE_MS) {
    stableState = rawState;

    // INPUT_PULLUP means LOW is pressed. Hold the shortcut for exactly as long
    // as the physical button remains down, then release it.
    if (Bluefruit.connected()) {
      if (stableState == LOW) {
        pressCtrlShiftSlash();
      } else {
        bleHid.keyRelease();
      }
    }
  }

  // The Seeed/Adafruit nRF52 core sleeps the CPU while this task is delayed.
  delay(POLL_INTERVAL_MS);
}
