# Firmware

This PlatformIO project builds Arduino on ESP-IDF for the 4 MB ESP32-C3-DevKitM-1. The environment is `c3`.

## Reproducible build

The tested toolchain uses Python 3.12, PlatformIO Core 6.2.0 and setuptools 80.10.2. On Linux or macOS, run these commands inside this directory to create an isolated environment.

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install platformio==6.2.0 setuptools==80.10.2 pyserial==3.5
pio run -e c3
pio device list
pio run -e c3 -t upload --upload-port /dev/ttyUSB0
```

Use the port from `pio device list`. The first build downloads the platform and libraries pinned in [platformio.ini](platformio.ini). Keep [sdkconfig.defaults](sdkconfig.defaults) and [partitions.csv](partitions.csv) together. They set the C3 revision target, enable Arduino startup and define two application slots. The generated `sdkconfig.c3` stays local.

## Wi-Fi and recovery

### USB SETUP on a new board

After the first upload, a board with no saved Wi-Fi credentials and the default Stocks app scrolls **USB SETUP**. Keep the USB data cable connected and choose one setup method. Only one program can use the serial port at a time.

**Guided setup** — Close any serial monitor. From this directory, run the [USB helper](wifi_setup.py) in the Python environment above.

```sh
python wifi_setup.py /dev/ttyUSB0
```

Enter your 2.4 GHz network name and password, then confirm with `y`. The helper hides password entry and prints the dashboard URL on success.

**Manual setup** — Open a serial terminal at **115200 baud, 8N1** with local echo and logging disabled. Press Enter after each line and wait for the next prompt. Replace the bracketed descriptions with your own values, omitting the brackets.

```text
WIFI
<2.4 GHz network name>
<Wi-Fi password>
SAVE
```

The SSID must be 1–32 bytes and the password 8–63 bytes. The board tests the connection for up to 30 seconds. It writes the credentials to flash only after it gets an IP address. A failed attempt leaves the previous settings intact. To retry or change networks, send `WIFI` again.

Open the reported HTTP address from a device on the same network. Saved credentials survive restarts and wireless firmware updates.

### Startup and recovery

On a configured board, the display waits up to eight seconds for a home-network address. It scrolls the IP and port once, then resumes the saved app. If the connection takes longer, the app starts offline. The matrix announces the address when it becomes available and again if the address changes. Reconnecting to the same address does not repeat the announcement.

The setup hotspot **Tape-C3** remains available for recovery. Its name and address stay off the matrix. Use `STATUS` for the current connection or `AP` for the setup network details.

| Command | Action |
| --- | --- |
| `WIFI` | Enter the 2.4 GHz SSID and password on separate lines. Send `SAVE` to test or `CANCEL` to discard. |
| `STATUS` | Print the dashboard address or connection state. |
| `AP` | Show the device-specific key for the Tape-C3 setup network. Connect to it and open `http://192.168.4.1/` if needed. |
| `HELP` | List serial commands. |

The board stores settings in unencrypted NVS flash. Keep physical access to the serial port private. Anyone who can reach the HTTP dashboard can change display settings and restart the device. Keep it off public networks.

## Changing what the display shows

In **Matrix studio**, the selected tab controls the editor. **On device** identifies the app currently running. Use the app’s **Show**, **Send** or **Start** button to change it.

### Live view

**Live** mirrors the running app. Choose **Preview** or **Edit artwork** to work locally, then **View live** to return without sending changes. Up to two browsers or tabs can watch live at once. Hidden tabs release their connection and stop polling. Reopening a tab reconnects it.

If no frames arrive for about 2.3 seconds, the browser keeps the last image and requests a fresh 32 × 8 **Snapshot** over HTTP. When that succeeds, it replaces the stalled stream. **Live** returns when the stream resumes. **Reconnecting…** means the browser is retrying, with increasing delays after repeated failures. A full Wi-Fi outage prevents both snapshots and live frames.

### Free text and pixel art

- **Free text** accepts up to 200 Unicode code points. Choose left or right scroll, bounce, blink or still. Messages wider than 32 columns need a moving effect. ASCII uses the board font. Other glyphs use the browser’s fonts and may lose detail at eight pixels high. Check the preview, then choose **Send text**.
- **Pixel art** lets you tap or drag to draw. Start on a lit pixel to erase. With the grid focused, use the arrow keys to move and Space to toggle a pixel. An icon replaces the drawing. **Undo** restores it. You can mirror, scroll or blink the frame, or keep it still. Choose **Send artwork** to save it.

The browser sends pixels to the ESP32. The last sent message and drawing are saved separately and can play offline. Anyone with dashboard access can read the saved content and bus stop, so avoid sensitive messages.

### Bus arrivals

1. Enter a five-digit Singapore stop code, including any leading zeros. Choose **Show buses** to load all services. Changing the stop starts a new selection with every service included.
2. To narrow the list, choose **Clear** and tick the services you want. The preview and table follow your selection. **Select all** includes services that appear later too.
3. Choose **Show buses** again to save your selection. One checkbox covers all rows with that service number.

The matrix alternates between the service number and its next arrival. The dashboard shows up to three estimates per service and supports up to 40 service entries per stop.

| Indicator | Meaning |
| --- | --- |
| `m` or `′` | Minutes remaining |
| `ARR` | Less than a minute away |
| Dash | No estimate for that arrival |
| Dashed option | A saved service with no live arrivals |
| **No match** | The feed has services, but none match the selection |

### Weather

Choose one of 47 Singapore areas and select **Show weather**. The default is City. The ESP32 sends the area’s approximate coordinates to Open-Meteo. The display cycles through temperature in °C, current conditions, relative humidity and the chance of precipitation for the current hour when available.

### Pomodoro and countdown

| Timer | Settings | Controls |
| --- | --- | --- |
| Pomodoro | 1–99 focus minutes, 1–60 break minutes, 1–12 rounds | **Start focus**, pause, resume, skip a phase or reset |
| Duration | 1 second to 99:59:59 | **Start timer**, pause, resume or reset |
| Date and time | Future Singapore time through 19 January 2038 at 11:14 SGT | **Show countdown** |

Pomodoro defaults to four 25-minute focus periods with five-minute breaks. It finishes after the last focus period. The matrix uses `F` for focus, `B` for break and `P` for paused. Long event countdowns show days rounded up. Shorter ones show hours and minutes or minutes and seconds.

Focus sessions and duration timers keep running with the browser closed, the LEDs off or Wi-Fi disconnected. Starting another app or rebooting ends the session and keeps its preset. A saved date countdown resumes after the clock synchronizes.

### Stocks

Enter symbols such as `AAPL, MSFT`, choose **Add ticker**, then drag or use the arrows to reorder them. Set the refresh interval and choose **Save watchlist**. Select **Show stocks** to display the saved list. Choose **Pause & read** or **Continuous scroll** and save with **Apply style**.

- The watchlist accepts up to 300 symbols and 3,000 characters including commas. Each symbol starts with a letter and can contain up to 15 letters, digits, dots or dashes.
- The interval covers a full watchlist cycle. It defaults to five minutes and ranges from 1 to 1,440 minutes. Allow at least one minute per 30 symbols, rounded up.

## Live data

The ESP32 fetches data over HTTPS after clock synchronization. The dashboard does not need to stay open.

| Feed | Refresh | If the request fails |
| --- | --- | --- |
| Yahoo Finance USD quotes | Background watchlist cycle in all apps, at least two seconds between requests | HTTP 429 pauses requests for one minute. Quotes can be delayed and the endpoint may change. |
| Singapore bus arrivals | Every 30 seconds while active | Retry after one minute. Discard data after 90 seconds. |
| Singapore weather | Every 15 minutes while active | Retry after three minutes, or 15 minutes if rate-limited. Readings expire after 45 minutes. |

Bus mode sends the stop code to [ArriveLah](https://github.com/cheeaun/arrivelah), an independent proxy for [LTA DataMall](https://datamall.lta.gov.sg/content/datamall/en/dynamic-data.html). Singapore LTA provides arrival data. The [Singapore forecast areas published by NEA](https://data.gov.sg/datasets/d_3f9e064e25005b0e42969944ccaf2e7a/view) supply the area names and coordinates. Both datasets are available under the [Singapore Open Data Licence](https://data.gov.sg/open-data-licence).

Weather data by [Open-Meteo](https://open-meteo.com/en/docs) under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Its [free tier](https://open-meteo.com/en/pricing) covers personal, non-commercial use without an API key.

## Device settings

- **LED display** sets speed from 1 to 10 and brightness from 1 to 4. Choose **Apply display** to save both.
- **Turn display off** blanks the LEDs while timers, schedules and network requests continue. The power setting survives a reboot. If **Turn display on** leaves the matrix dark, check **Night mode**.
- **Night mode** dims or blanks the display during the selected hours in Singapore time (UTC+8).
- **System** shows uptime, Wi-Fi signal, current free heap and the lowest free heap since boot. **Restart device** preserves saved settings. Use the serial `STATUS` command if the address changes.

### App schedule

The schedule starts disabled. Save the content or settings for each app first. Choose **Add switch**, set a time, select an app and mark the days. Tick **Enabled** and choose **Save app schedule**. You can add up to 12 switches. Two switches cannot share a minute on the same day.

Switches fire at the specified Singapore clock minute after synchronization. A manual selection lasts until the next switch. Scheduled focus sessions and duration timers start fresh with their saved settings. Expired date targets are skipped. The board skips missed minutes while powered off and can repeat a switch if it restarts in that same minute.

## Firmware layout

- [main.cpp](src/main.cpp) drives the four FC-16 modules with MD_Parola. The FreeRTOS worker `fetchTask()` handles HTTPS for quotes, arrivals and weather. The main loop queues requests in `schedule()` and updates the display in `scroll()`. Keep `matrix.displayAnimate()` running between frames.
- [ui.h](src/ui.h) embeds the dashboard. [The editor](src/studio_ui.h) fetches the font and saved content with `GET /content`. [The playback code](src/content.h) validates `POST /content` and saves a separate `matrix1` NVS record. Columns run left to right with the top LED in bit zero. [The renderer](src/matrix_frames.h) needs no network or per-frame allocation.
- [mirror.h](src/mirror.h) serves `GET /frames` as server-sent events. Each event contains one app digit (0–6), one display-state digit (0 for normal, 1 for dimmed, 2 for off) and 64 hexadecimal characters encoding the 32 columns. An unchanged image gets a heartbeat about every 1.5 seconds. Each viewer finishes any partial write before sending the latest frame. The browser paints at most once per animation frame.
- [compress_ui.py](compress_ui.py) generates gzip assets during the PlatformIO build. [dashboard_http.h](src/dashboard_http.h) serves compressed or plain assets and JSON using two non-blocking response slots. Each slot sends up to 1,440 bytes per loop iteration. The one-shot `GET /frame` response contains the same 66 characters as one stream event, without the SSE wrapper.
- On this USB-powered display, v1.1.1 disables modem sleep continuously. This can increase idle power use. The station scans all channels for the strongest matching access point at join time, which may take longer. Automatic reconnect remains enabled. [The fallback](src/reconnect.h) waits for 30 continuous seconds offline before forcing a retry. `GET /state` reports the firmware version and the driver’s transmit limit, power-saving mode and configured channel width under `wifi`. The transmit limit is a ceiling, not measured output power.
- [apps_core.h](src/apps_core.h) defines timer phases and weekly schedule matching. [tools_ui_api.h](src/tools_ui_api.h) applies scheduled switches and handles power and timer commands. [features.h](src/features.h) handles night mode.

## Host tests

To check startup, timers, scheduling, live data parsing, rendering and storage without a board, run these commands from the firmware directory. The content harness uses simulated preferences, HTTP requests and display hardware.

```sh
# After PlatformIO has installed ArduinoJson
g++ -std=c++11 tests/reconnect.cpp -o /tmp/matrix-reconnect && /tmp/matrix-reconnect
g++ -std=c++11 tests/startup.cpp -o /tmp/matrix-startup && /tmp/matrix-startup
g++ -std=c++11 -I.pio/libdeps/c3/ArduinoJson/src tests/apps.cpp -o /tmp/matrix-apps && /tmp/matrix-apps
g++ -std=c++11 -I.pio/libdeps/c3/ArduinoJson/src tests/arrivals.cpp -o /tmp/matrix-buses && /tmp/matrix-buses
g++ -std=c++11 tests/frames.cpp -o /tmp/matrix-frames && /tmp/matrix-frames
g++ -std=c++11 -Itests/fake tests/frames_retry.cpp -o /tmp/matrix-retry && /tmp/matrix-retry
g++ -std=c++11 tests/content.cpp -o /tmp/matrix-content && /tmp/matrix-content
```

## Wireless updates

The dashboard accepts signed `.ota` and legacy `.tape` packages. Both use the same SHA-256 digest, RSA-2048 signature and firmware image. Only the filename changes.

Dashboards through v1.1.1 check for a lowercase `.tape` suffix before uploading. Use the v1.1.2 legacy download once, or rename a copy of the signed `.ota` file to end in `.tape`. Install only one copy. Reload the dashboard after reboot to use `.ota` next time.

The [verification key](src/public.h) is public. Its matching private key is excluded from this repository. A new build can always be installed over USB. For an independent signing setup, put your own RSA-2048 public key in `src/public.h` and flash that build by USB first.

With the matching private key stored outside the checkout, build and sign from this directory.

```sh
pio run -e c3
sh sign.sh /path/to/private.pem
```

The [signing script](sign.sh) checks the signature and writes `esp32-matrix-display.ota`. In **Device settings → System → Wireless firmware update**, select the package and keep the board powered through reboot. [The updater](src/update.h) verifies the package and writes the inactive slot. This application check does not enable hardware secure boot or rollback protection.
