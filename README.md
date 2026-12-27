# ESP32 Matrix Display

A 32 × 8 LED desk display with seven built-in apps. Check your next bus, start a focus session or draw pixel art from a browser on your Wi-Fi network. The ESP32-C3 serves the dashboard and runs the display even after you close the browser.

<p align="center">
  <img src="docs/hardware-demo.gif" width="640" alt="A working ESP32 display cycling through Singapore bus services 58, 105, 109 and 133 and their arrival times"><br>
  <em>Bus arrivals in Singapore on the assembled MAX7219 FC-16 display, filmed through the white diffuser.</em>
</p>

[Quick start](#quick-start) · [Wiring](#wiring) · [Firmware guide](firmware/README.md) · [Print V7.2](CAD/V7.2/README.md) · [STEP assembly](CAD/V7.2/V7.2_Assembly.step)

## Seven apps on one matrix

In **Matrix studio**, each tab shows only the controls for that app. The **On device** label tells you what’s playing. You can preview a change without interrupting the matrix, then use the app’s **Send**, **Show** or **Start** button to put it on the display.

The previews below use sample data. The Stocks app shows the ticker, price and daily change in **Pause & read** mode.

<table>
  <tr><th width="46%">Matrix preview</th><th>App controls</th></tr>
  <tr>
    <td><img src="docs/apps/stocks.gif" alt="AAPL at $225.48, up 1.26%, followed by NVDA at $138.72, down 0.84%" width="400"></td>
    <td><strong>Stocks</strong><br>Build and reorder a watchlist of up to 300 USD tickers. Set the refresh interval and read the symbol, price and daily change with <strong>Pause &amp; read</strong> or <strong>Continuous scroll</strong>.</td>
  </tr>
  <tr>
    <td><img src="docs/apps/free-text.gif" alt="HELLO, a heart and ESP32 scrolling to the left" width="400"></td>
    <td><strong>Free text</strong><br>Write up to 200 characters, insert symbols and preview left or right scrolling, bounce, blink or still text.</td>
  </tr>
  <tr>
    <td><img src="docs/apps/pixel-art.gif" alt="Drawing a pulse line on either side of a heart" width="400"></td>
    <td><strong>Pixel art</strong><br>Draw and erase on a 32 × 8 grid. Start from a built-in icon, undo a stroke, mirror the image or add motion.</td>
  </tr>
  <tr>
    <td><img src="docs/apps/bus-arrivals.gif" alt="A bus icon and service number followed by the wait in minutes or ARR" width="400"></td>
    <td><strong>Bus arrivals</strong><br>Enter a five-digit Singapore bus stop code. Pick individual services or <strong>Select all</strong>. The matrix cycles through the next arrivals and the dashboard shows up to three estimates per service.</td>
  </tr>
  <tr>
    <td><img src="docs/apps/weather.gif" alt="Temperature, cloud cover, humidity and chance of rain" width="400"></td>
    <td><strong>Weather</strong><br>Choose from 47 Singapore areas. See temperature in °C, conditions, humidity and the hourly chance of rain.</td>
  </tr>
  <tr>
    <td><img src="docs/apps/pomodoro.gif" alt="The last five seconds of focus time followed by a five-minute break" width="400"></td>
    <td><strong>Pomodoro</strong><br>Set focus time, break time and rounds. Pause, resume, skip a phase or reset. The default is four 25-minute rounds with five-minute breaks.</td>
  </tr>
  <tr>
    <td><img src="docs/apps/countdown.gif" alt="An eight-second timer counting down to DONE" width="400"></td>
    <td><strong>Countdown</strong><br>Start a duration timer up to 99:59:59 or count down to a date and time in Singapore.</td>
  </tr>
</table>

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

Install PlatformIO Core and connect the ESP32-C3 with a USB data cable. From the repository root, run the following commands. Replace `/dev/ttyUSB0` with the port reported by `pio device list`, such as `COM5` on Windows.

```sh
cd firmware
pio device list
pio run -e c3
pio run -e c3 -t upload --upload-port /dev/ttyUSB0
```

### USB SETUP on a new board

A freshly flashed board with no saved Wi-Fi settings scrolls **USB SETUP**. Leave the USB cable connected. You can configure Wi-Fi directly over the serial port without joining a setup network.

1. Open a serial terminal on the same port at **115200 baud, 8N1**. Disable local echo and session logging so the password stays out of the terminal history.
2. Type `WIFI` and press Enter. Wait for each prompt before sending the next line.
3. Enter your **2.4 GHz network name (SSID)**, then your **Wi-Fi password**, pressing Enter after each.
4. Send `SAVE`. The board tests the connection for up to 30 seconds and saves the credentials only after it gets an IP address.
5. Open the HTTP address shown on the matrix from a device on the same network. Send `STATUS` over USB to see the address again.

If you prefer a guided setup, close the serial terminal and run `python3 wifi_setup.py /dev/ttyUSB0` from the firmware directory with `pyserial` installed. The [firmware guide](firmware/README.md#wi-fi-and-recovery) covers both methods and recovery.

On later boots, the matrix scrolls the home-network IP address and port once, then resumes the saved app. If Wi-Fi takes longer than eight seconds, the app starts offline and the matrix shows the address when it connects.

Try **Free text** first. Type `ESP32`, choose a scrolling effect and select **Send text**. You can close the browser once the message is saved.

Use a trusted network. The local HTTP dashboard has no login.

## Enclosure

![Render of the matrix display enclosure with ESP32 in red dots across the white diffuser and the USB port on the right](docs/display.png)

The **V7.2** PLA enclosure measures **135.8 × 39.6 × 37.8 mm**. Print the [front](CAD/V7.2/V7.2_Front.stl) and [rear](CAD/V7.2/V7.2_Rear.stl) as a pair so the hook engages the matching pocket opposite the fifth screw.

For a new build, also print the [five-hole matrix bracket](CAD/V7.2/Matrix_bracket.stl) and [white diffuser](CAD/V7.2/Diffuser_0.6_guided.stl). You can reuse these parts if you already have them.

See the [V7.2 print and assembly guide](CAD/V7.2/README.md) for print orientation, PLA settings and assembly steps. Download the [interactive viewer](CAD/V7.2/V7.2_Viewer.html) and open it locally to inspect the latch, cross-sections and exploded view.
