# ESP32 Matrix Display

A 32 × 8 LED desk display with seven built-in apps. Check your next bus, start a focus session or draw pixel art from a browser on your Wi-Fi network. The ESP32-C3 serves the dashboard and runs the display even after you close the browser.

![V7 enclosure with ESP32 in red dots across the white diffuser and the USB port on the right](docs/display.png)

[Quick start](#quick-start) · [Wiring](#wiring) · [Firmware guide](firmware/README.md) · [Print the enclosure](CAD/README.md) · [STEP assembly](CAD/V7_Assembly.step)

## Seven apps on one matrix

In **Matrix studio**, each tab shows only the controls for that app. The **On device** label tells you what’s playing. You can preview a change without interrupting the matrix, then use the app’s **Send**, **Show** or **Start** button to put it on the display.

| App | What you can do |
| --- | --- |
| **Stocks** | Build and reorder a watchlist of up to 300 USD tickers. Set the refresh interval and read the symbol, price and daily change with **Pause & read** or **Continuous scroll**. |
| **Free text** | Write up to 200 characters, insert symbols and preview left or right scrolling, bounce, blink or still text. |
| **Pixel art** | Draw and erase on a 32 × 8 grid. Start from a built-in icon, undo a stroke, mirror the image or add motion. |
| **Bus arrivals** | Enter a five-digit Singapore bus stop code. Pick individual services or **Select all**. The matrix cycles through the next arrivals and the dashboard shows up to three estimates per service. |
| **Weather** | Choose from 47 Singapore areas. See temperature in °C, conditions, humidity and the hourly chance of rain. |
| **Pomodoro** | Set focus time, break time and rounds. Pause, resume, skip a phase or reset. The default is four 25-minute rounds with five-minute breaks. |
| **Countdown** | Start a duration timer up to 99:59:59 or count down to a date and time in Singapore. |

The board fetches quotes from Yahoo Finance, Singapore bus arrivals from LTA via ArriveLah and weather from Open-Meteo. These integrations need no API key for personal use. Quotes can be delayed or rate-limited. See [data sources and refresh intervals](firmware/README.md#live-data) for details.

## Schedule your day

Under **Device settings → App schedule**, choose **Add switch**, set the time, app and days, then tick **Enabled** and choose **Save app schedule**. You can save up to 12 switches. Times use Singapore time (UTC+8).

Here’s an example weekday routine. Scheduling is off by default.

| Monday–Friday | App | What happens |
| --- | --- | --- |
| 07:15 | Weather | Check the chance of rain before leaving. |
| 07:30 | Bus arrivals | Cycle through the services saved for your stop. |
| 09:00 | Pomodoro | Start a fresh focus session with your saved durations. |
| 18:00 | Free text | Show the last message you sent. |

Set up each app once before scheduling it. A manual app change lasts until the next scheduled switch.

## Shared controls

- **LED display** adjusts scroll speed and brightness. Turning the display off blanks the LEDs while timers, schedules and the dashboard keep running.
- **Night mode** dims or blanks the matrix during your chosen hours.
- **System** shows uptime, Wi-Fi signal and free memory. You can restart the board or install a [signed wireless update](firmware/README.md#wireless-updates).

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
5. Try **Free text** first. Type `ESP32`, choose a scrolling effect and select **Send text**. The message runs on the board and stays saved when you close the browser.

Use a trusted network. The local HTTP dashboard has no login. For serial commands, saved settings and recovery, see the [firmware guide](firmware/README.md#wi-fi-and-recovery).

## Enclosure

The V7 PLA case measures **135.8 × 39.6 × 37.8 mm**. Two tabs retain the ESP32 on the rear tray. A hidden front clip sits opposite the fifth screw at the USB end.

![Exploded CAD view of the front housing, diffuser, matrix, five-hole bracket, ESP32, rear tray and five screws](docs/exploded.png)

The [print and assembly guide](CAD/README.md) lists the four parts and explains the fifth insert. Download [the interactive viewer](CAD/V7_Viewer.html) and open it locally to rotate the assembly or inspect the clip, ESP32 tabs and screw positions in cross-section.
