# E32R28T + RATTMOTOR GRBL 1.1f

This fork targets the LCDWIKI E32R28T (ESP32-WROOM-32E, ILI9341 240x320, resistive XPT2046 touch) and the RATTMOTOR controller confirmed by its `Grbl 1.1f` startup banner.

## UART wiring

Use the E32R28T board's 4-pin connector marked `UART` (labels in the board photo: GND, TXD, RXD). These map to ESP32 GPIO 1 (TX0) and GPIO 3 (RX0). In this firmware profile Grbl uses `Serial2` remapped to those pins at 115200 baud.

| E32R28T UART header | ESP32 GPIO | RATTMOTOR offline header | Connection |
|---|---:|---|---|
| TXD | GPIO 1 | RXD | Direct: 3.3 V TX to controller RX |
| RXD | GPIO 3 | TXD | Through a 5 V to 3.3 V divider/level shifter |
| GND | GND | GND | Common ground |
| 5V/VIN, if present | — | +5V | Do not connect |
| — | — | RESET | Do not connect |

The controller's TXD was measured by the user at 4.696 V relative to GND, and RESET at the same voltage. Do not feed either 5 V signal directly into an ESP32 GPIO. For a resistor divider, put 1 kΩ between controller TXD and CYD RXD, then 2 kΩ between CYD RXD and common GND. This gives approximately 3.13 V at the ESP32 input. A suitable logic-level shifter can be used instead.

The RATTMOTOR offline connector diagram supplied for this controller shows two rows:

```text
+5V   GND   TXD   RXD
+5V   GND   RESET   (unused)
```

This describes signal order as oriented in the supplied connector diagram. Verify header pin 1/key orientation on the physical board before attaching wires. Never connect either +5 V pin to the CYD power pin. The UART header on the CYD shares GPIO 1/3 with its USB-to-serial interface; avoid simultaneous USB serial use and CNC UART communication.

## E32R28T board pins used by firmware

| Function | GPIO |
|---|---:|
| LCD SCK / MOSI / MISO | 14 / 13 / 12 |
| LCD CS / DC / reset | 15 / 2 / EN |
| LCD backlight | 21 |
| Touch CS / SCK / MOSI / MISO / IRQ | 33 / 25 / 32 / 39 / 36 |
| microSD CS / SCK / MOSI / MISO | 5 / 18 / 23 / 19 |
| CNC UART RX / TX | 3 / 1 |

The board has no CH376S USB host; the E32R28T profile skips its initialization. The web interface supports file upload over Wi-Fi to microSD when a card is installed.

## Build and status

Build firmware with `pio run -e e32r28t` and the web filesystem with `pio run -e e32r28t -t buildfs`. The profile was compiled and flashed; the user confirmed that the display boots and touch calibration completes. SD card operation and UART communication with the CNC have not yet been verified on hardware. Keep the CNC UART disconnected until the connector orientation and level adaptation are checked.
