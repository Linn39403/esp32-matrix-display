# ESP32 Matrix Display

A 32 × 8 LED desk display with a Wi-Fi dashboard and a 3D-printed case. An ESP32-C3 sits behind four MAX7219 modules, leaving the front clear for a single white diffuser.

![V7 enclosure with ESP32 in red dots across the white diffuser and the USB port on the right](docs/display.png)

[Build the firmware](#quick-start) · [Wire the matrix](#wiring) · [Print the enclosure](CAD/README.md) · [Download the STEP assembly](CAD/V7_Assembly.step)

## What it displays

The included firmware turns the display into a stock ticker. It fetches USD quotes from Yahoo Finance over HTTPS and serves the controls from the ESP32 itself. No API key or companion server is required. The quote endpoint can change, rate-limit requests or return delayed prices.

Choose **Pause & read** to see the symbol, price and daily change in sequence, or **Continuous scroll** to run them across the display. From the same dashboard you can reorder the watchlist, set a refresh interval, adjust speed and brightness, schedule quiet hours and restart the board.

The render shows example text. On startup the firmware scrolls the device address and port. To adapt the display to other data, start with [the firmware guide](firmware/README.md#changing-what-the-display-shows).

## Hardware

| Part | Quantity | Details |
| --- | ---: | --- |
| ESP32-C3-DevKitM-1 | 1 | 4 MB flash and a Micro-USB data cable |
| MAX7219 matrix | 1 | FC-16 board with four chained 8 × 8 modules |
| Hookup wires | 5 | Low-profile soldered connections at the matrix input |
| Printed parts | 4 | Front, rear, five-hole matrix bracket and one diffuser |
| M3 hardware | 1 set | Five M3 × 16 mm socket-head screws, four nuts and one threaded insert |

## Wiring

Disconnect USB before wiring. Use the header marked **IN** on the matrix. The pin numbers below match the display constructor in [main.cpp](firmware/src/main.cpp).

| Matrix input | ESP32-C3 connection |
| --- | --- |
| VCC | 5V rail |
| GND | GND |
| DIN | GPIO4 |
| CS / LOAD | GPIO5 |
| CLK | GPIO6 |

The prototype uses direct wiring and low brightness. The [MAX7219 data sheet, page 3](https://www.analog.com/media/en/technical-documentation/data-sheets/max7219-max7221.pdf) specifies a 3.5 V minimum logic high at 5 V. The C3's 3.3 V signals fall below that guarantee. For a build that meets the input specification, translate DIN, CS and CLK to 5 V. Check the display current against your power budget and follow the [DevKit power and pin guide](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32c3/esp32-c3-devkitm-1/user_guide.html).

## Quick start

1. Install PlatformIO Core and connect the board over USB. Replace `/dev/ttyUSB0` with your serial port, such as `COM5` on Windows.
2. From the repository root, build and upload the firmware.

   ```sh
   cd firmware
   pio run -e c3
   pio run -e c3 -t upload --upload-port /dev/ttyUSB0
   ```

3. Close any serial monitor. Run the Wi-Fi helper in a Python environment with `pyserial` installed.

   ```sh
   python3 wifi_setup.py /dev/ttyUSB0
   ```

4. Enter your 2.4 GHz network name and password. Once connected, open the HTTP address shown on the matrix from a device on the same network. The dashboard listens on port 80.
5. Add a symbol such as `AAPL`, choose the interval and select **Save watchlist**. Quotes start after the device clock synchronizes.

Use a trusted network. The local dashboard has no user login. See [USB setup, recovery and signed updates](firmware/README.md) for the serial commands and storage details.

## Enclosure

The V7 PLA case measures **135.8 × 39.6 × 37.8 mm**. Two tabs retain the ESP32 on the rear tray. A hidden front clip sits opposite the fifth screw at the USB end.

![Exploded CAD view of the front housing, diffuser, matrix, five-hole bracket, ESP32, rear tray and five screws](docs/exploded.png)

The [print and assembly guide](CAD/README.md) lists the four parts and explains the fifth insert. Download [the interactive viewer](CAD/V7_Viewer.html) and open it locally to rotate the assembly or inspect the clip, ESP32 tabs and screw positions in cross-section.
