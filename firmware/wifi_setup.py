#!/usr/bin/env python3
"""Set up the Tape-C3 over UART. Requires pyserial. Never takes secrets as arguments."""
import argparse
import getpass
import sys
import time
import serial


def wait_for(link, expected, timeout=7):
    end = time.monotonic() + timeout
    while time.monotonic() < end:
        line = link.readline().strip()
        if line.startswith(expected):
            return line
        if b"Settings unchanged" in line or b"Device busy" in line:
            raise RuntimeError("Setup did not complete. Check the Wi-Fi credentials and try again.")
    raise RuntimeError("No expected reply. Check the firmware and port. Send STATUS to verify the address.")


def send(link, data):
    link.write(data + b"\n")
    link.flush()


def setup(port):
    if not sys.stdin.isatty():
        raise RuntimeError("Use an interactive terminal for private password entry.")
    name = input("2.4 GHz network name: ").encode()
    password = getpass.getpass("Wi-Fi password (hidden): ").encode()
    if not 1 <= len(name) <= 32 or not 8 <= len(password) <= 63 or any(
        c < 32 or c == 127 for c in name + password
    ):
        raise RuntimeError("Use a 1–32 byte SSID and an 8–63 byte password without control characters.")
    if input("Temporarily reconnect and save only after getting an IP? [y/N] ").lower() != 'y':
        return
    link = serial.Serial(None, 115200, timeout=.3, write_timeout=2)
    link.dtr = link.rts = False
    link.port = port
    with link:
        time.sleep(2.5)
        link.reset_input_buffer()
        link.write(b'\x03')
        wait_for(link, b'Cancelled.')
        try:
            send(link, b'WIFI')
            wait_for(link, b'SSID (')
            send(link, name)
            wait_for(link, b'Password (')
            send(link, password)
            wait_for(link, b'Type SAVE')
            send(link, b'SAVE')
            print('Checking connection…')
            reply = wait_for(link, b'USB settings saved. http://', 38)
            print(reply.decode('ascii', errors='ignore'))
        except (KeyboardInterrupt, RuntimeError):
            link.write(b'\x03')
            link.flush()
            raise


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('port', nargs='?', default='/dev/ttyUSB0')
    try:
        setup(parser.parse_args().port)
    except KeyboardInterrupt:
        sys.exit("Interrupted. Check STATUS before retrying.")
    except (RuntimeError, serial.SerialException, EOFError) as exc:
        sys.exit(str(exc))
