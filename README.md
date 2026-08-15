# Wispr Flow BLE Button

A battery-powered, single-button Bluetooth keyboard built with a Seeed Studio
XIAO nRF52840. Holding the mechanical switch holds `Ctrl+Shift+/`, and releasing
the switch releases the shortcut. This makes it useful as a wireless
push-to-talk button for Wispr Flow.

## What it does

- Advertises over Bluetooth Low Energy as **Wispr Button**
- Acts as a standard BLE HID keyboard
- Holds `Ctrl+Shift+/` for exactly as long as the physical button is held
- Uses the XIAO's internal pull-up resistor, so the switch needs no external
  resistor
- Debounces both press and release transitions in software
- Uses conservative radio power and connection intervals for battery operation

## Hardware

| Quantity | Component | Notes |
| --- | --- | --- |
| 1 | Seeed Studio XIAO nRF52840 | Standard version; the Sense model is not required |
| 1 | Pre-wired Cherry MX-compatible mechanical keyboard switch | Normally open; supplied inside a removable clear plastic outer casing |
| 1 | LP502030 3.7 V single-cell LiPo battery | Confirm connector polarity before connecting |
| 1 | 8.5 × 3.5 × 3.5 mm SPST slide switch | Wired inline with the battery connection |
| 2 | Short hookup wires | Connect the keyboard switch to `D0` and `GND` |
| 1 | USB-C data cable | Needed for programming and optional USB power |

Optional mechanical parts such as a keycap and enclosure depend on the desired
physical build and are not required electrically.

> [!IMPORTANT]
> The pre-wired Cherry MX switch used in this build comes inside a clear plastic
> outer casing. Remove that outer casing to access its two wires before wiring
> the button. Do not take apart the internal switch mechanism itself. The two
> switch wires have no polarity, so either wire can connect to `D0` or `GND`.

> [!CAUTION]
> LiPo connector polarity is not universal. Verify that battery positive reaches
> `BAT+` and battery negative reaches `BAT-` before powering the board.

## Wiring

With the XIAO disconnected from USB and its battery switched off:

| From | To |
| --- | --- |
| Mechanical switch terminal 1 | XIAO `D0` |
| Mechanical switch terminal 2 | XIAO `GND` |
| LiPo positive | XIAO `BAT+` through the power switch |
| LiPo negative | XIAO `BAT-` |

The firmware configures `D0` as `INPUT_PULLUP`. The pin reads `HIGH` while the
button is idle and `LOW` when the switch connects it to ground.

## Arduino setup

### 1. Install the Seeed board package

1. Install and open [Arduino IDE](https://www.arduino.cc/en/software).
2. Open **Arduino IDE > Settings** on macOS.
3. Add this URL under **Additional boards manager URLs**:

   ```text
   https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json
   ```

4. Open **Tools > Board > Boards Manager**.
5. Search for **Seeed nRF52 Boards** and install it. This project was tested with
   version `1.1.13`. Do not select the mbed-based package.

### 2. Libraries

The Seeed nRF52 board package includes the Adafruit Bluefruit nRF52 libraries
used by this sketch, including `BLEHidAdafruit`. No separate BLE keyboard library
is required.

### 3. Select the board

Choose:

```text
Tools > Board > Seeed nRF52 Boards > Seeed XIAO nRF52840
```

Connect the board with a USB-C **data** cable and select its serial port under
**Tools > Port**.

### 4. Flash the firmware

1. Open [`Wispr_Button.ino`](Wispr_Button.ino) in Arduino IDE.
2. Click **Verify**.
3. Click **Upload**.
4. If uploading cannot find DFU mode, quickly double-tap the XIAO's tiny reset
   pads/button. A bootloader volume such as `XIAO-SENSE` may appear even when
   using the non-Sense board. Upload again while the bootloader is active.

## Pairing with macOS

1. Open **System Settings > Bluetooth**.
2. Find **Wispr Button** under Nearby Devices and click **Connect**.
3. macOS may open Keyboard Setup Assistant because the device identifies as a
   keyboard. Close the assistant; a one-button keyboard cannot complete its
   physical-layout test, and closing it does not undo Bluetooth pairing.
4. Configure Wispr Flow to use `Ctrl+Shift+/` as its push-to-talk shortcut.

Hold the hardware button to talk and release it to stop.

## Implementation notes

- Button input: `D0`, active low with `INPUT_PULLUP`
- Debounce interval: 25 ms
- BLE device name: `Wispr Button`
- BLE transmit power: -4 dBm
- Preferred connected interval: 30-50 ms
- HID key: keyboard `/` usage with Left Control and Left Shift modifiers

The sketch sends one HID key-down report after a debounced press and one
key-release report after a debounced release. It does not repeatedly tap the
shortcut while held.

## Troubleshooting

- **The device appears but Wispr Flow only flashes briefly:** Make sure this
  hold-to-talk version of the sketch is installed. Older versions sent a short
  tap instead of holding the shortcut.
- **Upload times out waiting for DFU:** Double-tap reset and upload again while
  the bootloader is visible.
- **The button behaves backward:** The switch must connect `D0` to `GND` only
  while pressed.
- **The Mac does not reconnect after flashing:** Select **Wispr Button** again in
  Bluetooth Settings. If necessary, forget the device and pair it again.
