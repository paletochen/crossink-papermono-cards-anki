# CrossInk-PaperMono-Cards

Custom [CrossInk](https://github.com/uxjulia/CrossInk) e-reader firmware adapted for the **M5Stack Paper Mono (C153 — Full LoRa + NFC edition)** with dynamic **Lock Screen Cards**, **RX8130CE + M5PM1 timed deep sleep**, capacitive touch UI, AW9967 frontlight control, and USB Drive mode.

## Hardware Support (M5Stack Paper Mono Full, C153)
- **SoC & Memory**: ESP32-S3R8 (dual-core @ 240 MHz), 16 MB Flash, 8 MB Octal PSRAM (FreeType scalable `.ttf`/`.otf` fonts + PSRAM-backed grayscale framebuffers).
- **Display & Frontlight**: 3.97" 480×800 SSD1677 e-paper panel (`PaperMonoDriver`) + AW9967 PWM frontlight via M5PM1.
- **Touch & Buttons**: FT6336G capacitive touchscreen + 2 user buttons (`GPIO2`/`GPIO3`) + M5PM1 Power button.
- **Power & Battery Savings**:
  - Full M5PM1 hardware shutdown in sleep; **RX8130CE external hardware RTC alarm → M5PM1 GPIO0** for wall-clock aligned Cards wakeups with microamp standby power.
  - Unused **SX1262 LoRa (`M5PM1 GPIO2`)** and **ST25R3916 NFC (`M5IOE1 IO4`)** rails are explicitly powered off at boot and before sleep to maximize battery life.
- **Storage & USB**: Native SDMMC MicroSD + TinyUSB Mass Storage (**USB Drive** mode).

## Default Controls (Paper Mono)
| Input | Menus | Reader |
| :--- | :--- | :--- |
| **Top button click (`GPIO2`)** | Up | Previous page |
| **2nd button click (`GPIO3`)** | Down | Next page |
| **Top button hold (`GPIO2`)** | Back | Back to Main Menu |
| **2nd button hold (`GPIO3`)** | Confirm / Select | Quick Actions popup |
| **Power button click** | Sleep on/off | Sleep on/off |
| **Both side buttons hold** | — | Reading Stats |
| **Touchscreen** | Tap items / swipe Back | Tap/swipe page turns, top swipe for Reader Menu, pinch font size |

## Building & Flashing

```bash
pio run -e papermono
pio run -e papermono -t upload
```

## OTA Updates
Configured to check GitHub Releases from [`paletochen/crossink-papermono-cards`](https://github.com/paletochen/crossink-papermono-cards/releases) using full CalVer versioning (`v2.1.0.YYYYMMDD.HHMM`) and dual-engine (`esp_http_client` + wolfSSL) fallback.
