#!/bin/sh
# Usage: sh sign.sh /path/to/private.pem [output.ota]
set -eu
image=.pio/build/c3/firmware.bin
key=${1:?Supply the matching RSA private key}
out=${2:-esp32-matrix-display.ota}
tmp=$(mktemp -d)
trap 'rm -f "$tmp/hash" "$tmp/sig" "$tmp/public"; rmdir "$tmp"' EXIT
openssl dgst -sha256 -binary "$image" > "$tmp/hash"
openssl dgst -sha256 -sign "$key" -out "$tmp/sig" "$image"
sed -n '/BEGIN PUBLIC KEY/,/END PUBLIC KEY/p' src/public.h > "$tmp/public"
openssl dgst -sha256 -verify "$tmp/public" -signature "$tmp/sig" "$image"
cat "$tmp/hash" "$tmp/sig" "$image" > "$out"
