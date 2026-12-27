# ESP32 Matrix Display

A 32 × 8 LED desk display with seven built-in apps. Check your next bus, start a focus session or draw pixel art from a browser on your Wi-Fi network. The ESP32-C3 serves the dashboard and runs the display even after you close the browser.

<p align="center">
  <img src="docs/hardware-demo.gif" width="640" alt="A working ESP32 display cycling through Singapore bus services 58, 105, 109 and 133 and their arrival times"><br>
  <em>Bus arrivals in Singapore on the assembled MAX7219 FC-16 display, filmed through the white diffuser.</em>
</p>

[Component list](#component-list) · [Download firmware](https://github.com/Linn39403/esp32-matrix-display/releases/latest) · [Quick start](#quick-start) · [Web dashboard](#use-the-web-dashboard) · [Wiring](#wiring) · [Firmware guide](firmware/README.md) · [Exploded view](#exploded-view) · [Print V7.2](CAD/V7.2/README.md) · [STEP assembly](CAD/V7.2/V7.2_Assembly.step)

<a id="hardware"></a>

## Component list

| Component | Quantity | What to look for |
| --- | ---: | --- |
| **ESP32-C3-DevKitM-1** | 1 | Espressif development board with 4 MB flash and Micro-USB. The prebuilt firmware requires chip revision 0.2 or later. |
| **MAX7219 FC-16 4-in-1 LED dot matrix** | 1 | One board with four 8 × 8 modules side by side, giving a **32 × 8** display. The prototype uses red LEDs. |
| Micro-USB data cable | 1 | For flashing the firmware and setting up Wi-Fi over USB. |
| Hookup wires | 5 | Connect VCC, GND, DIN, CS and CLK to the **IN** end of the matrix. See the [wiring table](#wiring) and voltage guidance before connecting. |

**Optional V7.2 enclosure.** The prototype matrix measures 128.6 × 31.13 × 14.65 mm including solder joints. Check your module before printing. The case uses low-profile soldered leads, [four printed parts](CAD/V7.2/README.md) (front, rear, five-hole bracket and white diffuser), five M3 × 16 mm socket-head screws, four M3 nuts and one M3 threaded insert.

## What's new in v1.1.2

Wireless updates now use **`.ota`**. If your dashboard asks for `.tape`, install the [legacy download](https://github.com/Linn39403/esp32-matrix-display/releases/download/v1.1.2/esp32-matrix-display-v1.1.2-legacy.tape) once. Both files contain identical signed firmware. Install only one.

After the [update](#quick-start), reload your dashboard and check for **v1.1.2** under **Device settings → System**. You can use `.ota` for future updates.

## What's new in v1.1.1

**The dashboard can now catch up when the LEDs keep scrolling but the preview freezes.** After about 2.3 seconds without a live frame, the browser asks the ESP32 for a single image over a separate connection. **Snapshot** means you’re seeing that image. **Live** returns automatically when streaming resumes.

- **Wi-Fi selection.** When joining a network, the ESP32 scans all channels and prefers the strongest matching access point. This helps when multiple access points share a network name. The initial connection may take longer.
- **Reconnect timing.** The Wi-Fi driver can recover from a brief interruption on its own. The firmware forces a retry only after 30 continuous seconds offline.
- **Radio settings.** The USB-powered display keeps Wi-Fi power saving off, which can increase idle power use. The test board reported a 20 MHz channel width and a 20 dBm transmit power limit.

In a test with Bus Arrivals running on an ESP32-C3, we paused the stream in the browser. A fresh snapshot appeared after 2.39 seconds and live updates resumed after 2.72 seconds. Recovery time depends on Wi-Fi conditions.

## Use the web dashboard

The ESP32 hosts the dashboard. You only need a browser on your phone or computer. If the matrix says **USB SETUP**, [connect the board to Wi-Fi first](#usb-setup-on-a-new-board).

1. **Find the address.** When the board connects to Wi-Fi, the matrix scrolls its IP address and port. If you missed it, send `STATUS` over USB at **115200 baud**.
2. **Open the dashboard.** Connect your phone or computer to the same Wi-Fi network as the ESP32. If the matrix shows `192.168.1.3:80`, enter `http://192.168.1.3:80/` in the browser’s address bar. Replace the example IP with your board’s address.
3. **Try a message.** In **Matrix studio**, select **Free text**, type `HELLO` in **Message** and choose **Scroll left** under **Effect**. Check the preview, then select **Send text**. When you see **On device · Free text**, you can close the browser.
4. **Adjust the LEDs.** Expand **Device settings → LED display**, adjust **Scroll speed** and **Brightness**, then select **Apply display**.

![ESP32 web dashboard showing all seven Matrix studio tabs, the HELLO preview, the Scroll left effect and the Send text button](docs/dashboard.png)

*The dashboard previews HELLO while the matrix still shows Weather. Select **Send text** to put the message on the LEDs.*

### Live view and unsent edits

**Live** mirrors the board’s 32 × 8 pixels across all seven apps. For example, when Weather switches from temperature to humidity, the preview follows. Choose **Preview** or **Edit artwork** to try changes locally. Select **View live** to check the board without sending your draft. Use the app’s **Show**, **Send** or **Start** button when you want the display to change.

Up to two tabs can watch live at once. Hidden tabs stop polling and release their stream. Gzip reduces the v1.1.1 dashboard HTML and JavaScript from 58,067 to 20,459 bytes. The ESP32 sends the files in small chunks so the LEDs can keep moving during downloads.

If you see **Waiting for frames…** or **Reconnecting…**, the last image may be stale. A full Wi-Fi outage blocks both live frames and snapshots. Close unused live views and check **Device settings → System** for Wi-Fi signal strength. The browser retries automatically.

**If the page won’t open**, check that the address starts with `http://` and that your network allows devices to reach each other. Use a trusted network because the dashboard has no login.

## Seven apps on one matrix

In **Matrix studio**, switching tabs changes the preview. **On device** shows what’s running on the LEDs. Use the new app’s **Show**, **Send** or **Start** button to switch the display.

The previews below use sample data. The Stocks app shows the ticker, price and daily change in **Pause & read** mode.

<table>
  <tr><th width="46%">Matrix preview</th><th>How to use each app</th></tr>
  <tr>
    <td><img src="docs/apps/stocks.gif" alt="AAPL at $225.48, up 1.26%, followed by NVDA at $138.72, down 0.84%" width="400"></td>
    <td><strong>Stocks</strong><br>Under <strong>Watchlist</strong>, enter <code>AAPL, NVDA</code> and select <strong>Add ticker</strong>. Set the refresh interval and select <strong>Save watchlist</strong>, then <strong>Show stocks</strong>. You can reorder up to 300 USD tickers. Under <strong>Reading style</strong>, choose <strong>Pause &amp; read</strong> or <strong>Continuous scroll</strong> and select <strong>Apply style</strong>.</td>
  </tr>
  <tr>
    <td><img src="docs/apps/free-text.gif" alt="HELLO, a heart and ESP32 scrolling to the left" width="400"></td>
    <td><strong>Free text</strong><br>Enter up to 200 characters and optionally insert symbols. Choose a scroll direction, bounce, blink or still, then select <strong>Send text</strong>. Long messages need a moving effect.</td>
  </tr>
  <tr>
    <td><img src="docs/apps/pixel-art.gif" alt="Drawing a pulse line on either side of a heart" width="400"></td>
    <td><strong>Pixel art</strong><br>Tap or drag on the 32 × 8 preview to draw. Start on a lit pixel to erase. You can use a preset, undo a stroke, mirror the image or add motion. Select <strong>Send artwork</strong>.</td>
  </tr>
  <tr>
    <td><img src="docs/apps/bus-arrivals.gif" alt="A bus icon and service number followed by the wait in minutes or ARR" width="400"></td>
    <td><strong>Bus arrivals</strong><br>Enter a five-digit Singapore stop code and select <strong>Show buses</strong> to load all services. To filter, select <strong>Clear</strong>, tick the services you want and select <strong>Show buses</strong> again. To restore every service, choose <strong>Select all</strong> and then <strong>Show buses</strong>. The table shows up to three arrivals per service.</td>
  </tr>
  <tr>
    <td><img src="docs/apps/weather.gif" alt="Temperature, cloud cover, humidity and chance of rain" width="400"></td>
    <td><strong>Weather</strong><br>Choose one of 47 Singapore areas under <strong>Forecast area</strong> and select <strong>Show weather</strong>. The matrix cycles through temperature in °C, conditions, humidity and the hourly chance of rain.</td>
  </tr>
  <tr>
    <td><img src="docs/apps/pomodoro.gif" alt="The last five seconds of focus time followed by a five-minute break" width="400"></td>
    <td><strong>Pomodoro</strong><br>Set focus time, break time and rounds, then select <strong>Start focus</strong>. The default is four 25-minute rounds with five-minute breaks. You can pause, resume, skip a phase or reset.</td>
  </tr>
  <tr>
    <td><img src="docs/apps/countdown.gif" alt="An eight-second timer counting down to DONE" width="400"></td>
    <td><strong>Countdown</strong><br>Choose <strong>Duration</strong>, set up to 99:59:59 and select <strong>Start timer</strong>. For an event, choose <strong>Date and time</strong>, enter the target in Singapore time and select <strong>Show countdown</strong>.</td>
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

The [latest release](https://github.com/Linn39403/esp32-matrix-display/releases/latest) includes ready-to-flash firmware, the V7.2 CAD ZIP and a **FLASHING.md** guide. Choose the file for your board.

| Board | File | Installation |
| --- | --- | --- |
| New ESP32-C3-DevKitM-1 with 4 MB flash, revision 0.2 or later | `*-factory.bin` | Flash over USB at `0x0`, then follow [USB SETUP](#usb-setup-on-a-new-board). **This erases all settings.** |
| Dashboard asks for `.tape` (v1.1.1 and earlier) | `*-legacy.tape` | Install this copy of v1.1.2 once, then reload the dashboard. |
| Dashboard accepts `.ota` (v1.1.2 and later) | `*.ota` | Select the signed update for your display. Older signed `.tape` files still work. |

**Wireless installation** — Open **Device settings → System → Wireless firmware update**, select the file and choose **Install update**. Leave power connected until the display restarts. The board verifies the signature and keeps your settings. If you already downloaded the `.ota` file for an older dashboard, you can rename its extension to `.tape`. Never rename a factory `.bin` for wireless use.

### Build from source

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
5. [Open the web dashboard](#use-the-web-dashboard) using the address shown on the matrix or printed in the terminal.

If you prefer a guided setup, close the serial terminal and run `python3 wifi_setup.py /dev/ttyUSB0` from the firmware directory with `pyserial` installed. The [firmware guide](firmware/README.md#wi-fi-and-recovery) covers both methods and recovery.

On later boots, the matrix scrolls the home-network IP address and port once, then resumes the saved app. If Wi-Fi takes longer than eight seconds, the app starts offline and the matrix shows the address when it connects.

## Enclosure

![Render of the matrix display enclosure with ESP32 in red dots across the white diffuser and the USB port on the right](docs/display.png)

The **V7.2** PLA enclosure measures **135.8 × 39.6 × 37.8 mm**. Print the [front](CAD/V7.2/V7.2_Front.stl) and [rear](CAD/V7.2/V7.2_Rear.stl) as a pair so the hook engages the matching pocket opposite the fifth screw.

For a new build, also print the [five-hole matrix bracket](CAD/V7.2/Matrix_bracket.stl) and [white diffuser](CAD/V7.2/Diffuser_0.6_guided.stl). You can reuse these parts if you already have them.

### Exploded view

![V7.2 enclosure, from left to right, showing the front shell with its hook, white diffuser, LED matrix, five-hole bracket, ESP32-C3, rear shell and five M3 screws](docs/exploded.png)

The white diffuser sits between the front shell and the LED matrix. The yellow bracket holds the matrix in place. The ESP32-C3 clips into the rear shell with its USB port facing the side opening. The wiring is omitted for clarity.

See the [V7.2 print and assembly guide](CAD/V7.2/README.md) for print orientation, PLA settings and assembly steps. Download the [interactive viewer](CAD/V7.2/V7.2_Viewer.html) and open it locally to inspect the latch, cross-sections and exploded view.
