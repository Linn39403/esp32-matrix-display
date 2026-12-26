# Firmware

This PlatformIO project builds Arduino on ESP-IDF for the 4 MB ESP32-C3-DevKitM-1. The environment is `c3`. The setup network and some dashboard labels use the device name **Tape-C3**.

## Reproducible build

The tested toolchain uses Python 3.12, PlatformIO Core 6.2.0 and setuptools 80.10.2. On Linux or macOS, run these commands inside this directory to create an isolated environment.

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install platformio==6.2.0 setuptools==80.10.2 pyserial==3.5
pio run -e c3
pio device list
pio run -e c3 -t upload --upload-port /dev/ttyUSB0
python wifi_setup.py /dev/ttyUSB0
```

Use the port from `pio device list`. The first build downloads the platform and libraries pinned in [platformio.ini](platformio.ini). Keep [sdkconfig.defaults](sdkconfig.defaults) and [partitions.csv](partitions.csv) together. They set the C3 revision target, enable Arduino startup and define two application slots. The generated `sdkconfig.c3` stays local.

## Wi-Fi and recovery

The [USB helper](wifi_setup.py) reads the password without echoing it. The board tests the connection for up to 30 seconds. It saves the new credentials only after getting an IP address.

For manual setup, open a serial terminal at **115200 baud, 8N1**, with local echo and logging disabled. Close other programs using the port.

| Command | Action |
| --- | --- |
| `WIFI` | Enter the 2.4 GHz SSID and password on separate lines. Send `SAVE` to test or `CANCEL` to discard. |
| `STATUS` | Print the dashboard address or connection state. |
| `AP` | Show the device-specific key for the Tape-C3 setup network. Connect to it and open `http://192.168.4.1/` if needed. |
| `HELP` | List serial commands. |

The board stores settings in unencrypted NVS flash. Keep physical access to the serial port private. Anyone who can reach the HTTP dashboard can change display settings and restart the device. Keep it off public networks.

## Dashboard behavior

- The watchlist accepts up to 300 symbols and 3,000 characters including commas. A symbol starts with a letter and can contain up to 15 letters, digits, dots or dashes.
- The interval covers a full watchlist cycle. It defaults to five minutes and ranges from 1 to 1,440 minutes. Allow at least one minute per 30 symbols, rounded up. Requests start at least two seconds apart. HTTP 429 pauses fetching for a minute.
- Speed runs from 1 to 10 and brightness from 1 to 4. Save the display controls separately from the watchlist.
- Night mode uses Singapore time (UTC+8). It can dim or blank the display while quotes continue to refresh.
- **Restart device** reboots the board and preserves saved settings. Use `STATUS` if the router assigns a different address.

## Changing what the display shows

The display uses four FC-16 modules and MD_Parola. In [main.cpp](src/main.cpp), `fetchTask()` retrieves quotes, `schedule()` queues requests and `scroll()` formats the next screen. For a different data source, start with the `Quote` and `Result` fields and the formatting in `scroll()`. Keep `matrix.displayAnimate()` running in the main loop so network requests do not stall the LEDs. The dashboard is embedded in [ui.h](src/ui.h). The schedule lives in [features.h](src/features.h).

## Wireless updates

The dashboard accepts signed `.tape` packages. The [verification key](src/public.h) is public. Its matching private key is excluded from this repository. A new build can always be installed over USB. For an independent signing setup, put your own RSA-2048 public key in `src/public.h` and flash that build by USB first.

With the matching private key stored outside the checkout, build and sign from this directory.

```sh
pio run -e c3
sh sign.sh /path/to/private.pem
```

The [signing script](sign.sh) checks the signature and writes `Tape-C3.tape`. In **System → Wireless firmware update**, select the package and keep the board powered through reboot. [The updater](src/update.h) verifies the package and writes the inactive slot. This application check does not enable hardware secure boot or rollback protection.
