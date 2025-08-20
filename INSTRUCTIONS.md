# Instructions

## 1) Build & Flash
```bash
cd firmware
idf.py set-target esp32
idf.py -p /dev/ttyUSB0 build flash monitor
```

## 2) Map GPIOs (edit `firmware/main/io_map.h`)
Set these to your real board pins:
- `PIN_WEPX_RXD_OUT` → WepeX RXD (isolated)
- `PIN_WEPX_TXD_IN`  ← WepeX TXD (isolated)
- `PIN_SSR_OUT`      → HVPS SSR (J8)
- `PIN_FAN_PWM`      → Fan PWM @25 kHz (J9)
- `PIN_FAN_TACH`     ← optional
- `PIN_LED_LOCAL`    → onboard LED
- `PIN_LED_EXT`      → external LED (J2)
- `PIN_HVPS_FB`      ← test switch
- `PIN_OPT_IN`       ← test switch
- `PIN_TEST_PLUG`    ← 6-pin test plug detect (J3)
- `PIN_THERMISTOR_ADC` ← thermistor input ADC
- `I2C_SCL` / `I2C_SDA` (if you wire a DAC)

## 3) Verify (OEM parity)
- Insert Test Plug → boot prints `TEST MODE IS DETECTED!` then `Accept Commands`.
- Single-char CLI on UART0@115200:
  - `i` → status line
  - `h` → toggle SSR (ON waits ~30s, OFF immediate)
  - `(` / `)` → fan step down/up
- `status` shows: HVPS ON/OFF, Fan %, CtrlV ~3.4–3.46V, Temp 25/83°C, HVPS_FB/OPT_IN bits.
- Fan carrier ~25 kHz on J9. RXD held LOW by default.

## Safety
- Isolate RXD/TXD lines.
- Pull-down on RXD at WepeX end (never float).
- Validate with low power limits before full operation.
