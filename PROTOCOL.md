# Throne Elite M1 (04F3:026F / 026E / 026D) — HID Protocol Specification

Status: **VERIFIED** (Reverse-engineered from `GamingMS.exe` v2.1.3 and verified against live `/dev/hidraw6`, PAW3220 sensor, and OpenMouse captures).

---

## 1. USB HID Transport (`hidapi-hidraw`)

- **Supported VID/PIDs**:
  - `0x04F3:0x026F` — 2.4G Wireless Receiver
  - `0x04F3:0x026E` — Wired USB Mouse
  - `0x04F3:0x026D` — Secondary Wireless / BT Receiver
- **Interface Selection**:
  - Open interface with `usage_page == 0x000A` (fallback: `interface_number == 1`), HID descriptor length 131 bytes.
  - Exposes Feature Reports `0x05` (31+1=32 B), `0x06` (31+1=32 B), `0xBC` (7+1=8 B), and Input Report `0x04` (31+1=32 B).
- **Thread safety**:
  - Single `hid_device*` guarded by a mutex; reader loop uses `hid_read_timeout(dev, buf, 64, 50)`.

### Status Probe (`GET Feature 0x05`, 32 bytes)
- Request: `buf[0] = 0x05`.
- Valid response starts with ASCII `"1010"`: `05 31 30 31 30 ...`
- `buf[5] != 0`: Mouse online (2.4G receiver).
- `buf[8]`, `buf[9]`: Firmware version bytes (wired).
- Triggers the device to emit a fresh Input Report `0x04` (~45 ms later).

### Input Report `0x04` (32 bytes, `buf[0] == 0x04`)
| Byte | Meaning | Values |
|---|---|---|
| `0` | Report ID | `0x04` |
| `1` | Mouse Online | `0` = offline/sleeping, `!= 0` = online |
| `2` | Active DPI Stage | `0..6` |
| `3` | Active Polling Rate Code | `0x08`=125Hz, `0x04`=250Hz, `0x02`=500Hz, `0x01`=1000Hz, `0x11`=2000Hz, `0x12`=4000Hz, `0x14`=8000Hz |
| `4` | Battery Percent | `0..100` |
| `5` | Charging State | `0` = discharging, `1` = charging, `2` = fully charged (force 100%) |
| `6` | Active Lighting Mode | `0x00`=Off, `0x01`=Colorful Streaming, `0x02`=Breathing, `0x03`=Steady, `0x04`=Neon, `0x05..0x09` |
| `7` | Run APP Trigger | `0` = none, `1..9` = button slot `buf[7] - 1` pressed |
| `8` | Max Polling Tier | `0x01`=1000Hz, `0x02`=2000Hz, `0x04`=4000Hz, `0x08`=8000Hz |
| `9` | Sensor ID Byte | `0x20`→`0x3220` (PAW3220), `0x04`→`0x3104`, `0x09`→`0x3809`, `0x06`→`0x0205`, `0x11`→`0x3311`, `0x25`→`0x3325`, `0x27`→`0x3327`, `0x12`→`0x3212`, `0x35`→`0x3335`, `0x60`→`0x3360`, `0x89`→`0x3389`, `0x95`→`0x3395`, `0x50`→`0x3950`, `0x70`→`0x0070`, `0x99`→`0x3399` |

---

## 2. Command Frame (`SET Feature 0x06`, ALWAYS 32 bytes)

```
[0] = 0x06       Report ID
[1] = cmd        Command byte
[2] = seq        u8, starts at 1, increments per command / retry
[3] = part       (partIndex << 4) | (totalParts & 0x0F); 0x01 for single packet
[4] = checksum   (sum(buf[0..31]) with buf[4]=0) & 0xFF
[5..31]          27-byte payload, zero-padded
```

**ACK Protocol**:
1. `hid_send_feature_report(dev, buf, 32)` (ALWAYS 32 bytes — Linux `hidraw` rejects 33 bytes).
2. Sleep `60 ms` (`120 ms` for `cmd 0x10`).
3. `hid_get_feature_report(dev, ack, 32)` with `ack[0] = 0x06`.
4. Success if `ack[1] != 0`. Otherwise retry up to 4 times (incrementing `seq`, recomputing `checksum`, sleeping `60 ms`).

---

## 3. Command Table

| Cmd | Name | Part | Payload Layout (starts at frame byte 5) |
|---|---|---|---|
| `0x01` | Key Mapping | `0x01` | 9 keys × 3 bytes (27 B). **Wire order swaps slot 3 & 4**: `[K0, K1, K2, K4, K3, K5, K6, K7, K8]` |
| `0x02` | DPI Table (X) | `0x02` | `[0]=activeStage (0..6)`, `[1]=enableMask`, `[2..15]=7×uint16_le(sensorCode)`, `[16..26]=0` |
| `0x02` | DPI Table (Y) | `0x12` | Same format as X (`part = 0x12`) |
| `0x03` | DPI Stage Colors | `0x01` | 8 × `[R, G, B]` (24 B) |
| `0x04` | Polling Rate | `0x01` | `[0]`: 125→`0x08`, 250→`0x04`, 500→`0x02`, 1000→`0x01`, 2000→`0x11`, 4000→`0x12`, 8000→`0x14` |
| `0x05` | Lift-Off Distance | `0x01` | `[0]`: Low/1mm→`0x01`, High/2mm→`0x02`, Ultra-low/0.7mm→`0x07` |
| `0x06` | Lighting | `0x01` | `[0]=0`, `[1]=mode (0..9)`, `[2]=((brightIdx+1)<<4)\|((speedIdx+1)&0xF)`, `[3]=direction (0/1)`, `[4..24]=0` |
| `0x07` | Power Management | `0x01` | `[0]=powerDownMinutes (1..60)`, `[1]=motionWakeup (0/1)`, `[2]=moveLightingOff (0/1)` |
| `0x08` | Sensor Advanced | `0x01` | `[0]=angleSnap (0/1)`, `[1]=motionSync (0/1)`, `[2]=rippleControl (0/1)` |
| `0x09` | Key Debounce | `0x01` | `[0]=debounceMs (0..30)` |
| `0x0F` | Factory Reset | `0x01` | `[0]=0xFF` |
| `0x11` | Macro Clear All | `0x01` | `[0]=0xFF` (sleep 60ms + ACK, then sleep 10ms before `0x10`) |
| `0x10` | Macro Upload | `(idx<<4)\|total` | `[0]=chunkLen+1`, `[1]=slot (1..9)`, `[2..26]=chunkBytes` (max 25 bytes/packet, sleep 120ms + ACK) |

---

## 4. Button Mapping 3-Byte Codes (`[type, p1, p2]`)

- **Disabled**: `00 00 00`
- **Mouse**: `10 01 00` Left, `10 02 00` Right, `10 04 00` Middle, `10 08 00` Backward, `10 10 00` Forward, `10 20 00` Wheel Up, `10 40 00` Wheel Down
- **Fire Key**: `30 <interval_ms 5..255> <loop 0..255>` (`loop=0` continuous while held; Triple Click = `30 32 03`)
- **DPI**: `40 01 00` DPI Loop, `40 02 00` DPI+, `40 03 00` DPI-
- **DPI Lock**: `50 <dpi_index> 00`
- **Special**: `60 04 00` Switch Lighting Effect, `60 05 00` Run APP, `60 06 00` Tilt Left, `60 07 00` Tilt Right, `60 08 00` Display Desktop
- **Keyboard / Combo**: `70 <hid_mod_mask> <hid_usage>`
  - Mod mask bits: `0x01`=LCtrl, `0x02`=LShift, `0x04`=LAlt, `0x08`=LGui, `0x10`=RCtrl, `0x20`=RShift, `0x40`=RAlt, `0x80`=RGui
  - Office presets: Copy `70 01 06`, Paste `70 01 19`, Cut `70 01 1B`, Select All `70 01 04`, New `70 01 11`, Save `70 01 16`, Print `70 01 13`, Open `70 08 08`, Undo `70 01 1D`
  - Window presets: My Computer `80 94 01`, Close Window `70 04 3D`, Display Desktop `60 08 00`, Run `70 08 15`, Minimize `70 08 51`, Maximize `70 08 52`
- **Multimedia (Consumer Control)**: `80 <usage_lo> <usage_hi>`
  - Media Select `80 83 01`, Prev Track `80 B6 00`, Next Track `80 B5 00`, Stop `80 B7 00`, Play/Pause `80 CD 00`, Mute `80 E2 00`, Volume+ `80 E9 00`, Volume- `80 EA 00`, Mail `80 8A 01`, Calculator `80 92 01`
- **Macro**: `90 <(loopType << 4) | (slot & 0x0F)> <loopCount>`
  - `slot`: `1..9`, `loopType`: `1`=while held, `4`=toggle until next press, `2`=repeat `loopCount` (`1..255`) times

---

## 5. Macro Wire Encoding (`cmd 0x10`)

Each action (up to 125 actions = 375 bytes) encodes to 3 bytes `[w0, w1, w2]`, folding any immediately following delay (`type == 0x03`, clamped `0..4095 ms`):
- `w0_base = (isUp ? 0x80 : 0x00) | ((delayMs >> 8) & 0x0F)`, `w1 = delayMs & 0xFF`
- Keyboard (`hid < 0x91`): `w0 = w0_base | 0x30`, `w2 = hid`
- Modifier (`0xE0..0xE7`): `w0 = w0_base | 0x20`, `w2 = 1 << (hid & 7)`
- Mouse Button (`0xF0..0xF4`): `w0 = w0_base | 0x10`, `w2 = 1 << (hid & 7)`
- Cursor X (`0xF5`): `w0 = w0_base | 0x40`, `w2 = int8_t(delta)` (`-127..127`)
- Cursor Y (`0xF6`): `w0 = w0_base | 0x50`, `w2 = int8_t(delta)` (`-127..127`)
- Wheel (`0xF7`): `w0 = w0_base | 0x60`, `w2 = int8_t(delta)` (`-7..7`)
