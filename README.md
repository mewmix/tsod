# WepeX Controller (ESP32)

Portable replacement firmware for the TSOD Main Controller using ESP32. Safe-by-default, drop-in factory compatibility (single-char CLI), and clean GPIO mapping in one header.

## Structure
- `firmware/` — ESP-IDF project (runnable skeleton)
- `docs/` — OEM PDFs/notes
- `INSTRUCTIONS.md` — Build/flash, GPIO mapping, verification checklist

## Quickstart
```bash
# ESP-IDF v5.x assumed installed + exported
cd firmware
idf.py set-target esp32
idf.py -p /dev/ttyUSB0 build flash monitor
```
