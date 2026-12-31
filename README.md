# CrossInk-PaperMono-Cards-Anki

Custom [CrossInk](https://github.com/uxjulia/CrossInk) e-reader firmware for the **M5Stack Paper Mono (C153 — Full LoRa + NFC edition)** combining:
1. Full **M5Stack Paper Mono** hardware bring-up (ESP32-S3R8, 8 MB PSRAM, SSD1677 480×800 grayscale, FT6336G capacitive touch, AW9967 PM1 PWM frontlight, SDMMC, TinyUSB MSC USB Drive, and explicit LoRa/NFC power-off for maximum battery life).
2. **Dynamic Lock Screen Cards** with **RX8130CE + M5PM1 hardware RTC timed shutdown** (wall-clock aligned refreshes with microamp standby).
3. **Touch-First Anki Flashcards** synced with your self-hosted [`paletochen/anki-sync-bridge`](https://github.com/paletochen/anki-sync-bridge) Docker service (shared seamlessly with XTEINK X3 via AnkiWeb).

## Anki Touch & Button Controls (Paper Mono)
- **Decks & Settings**: Tap any deck or setting directly (or scroll with side buttons + hold 2nd button to confirm).
- **Question Screen**: Tap the card or `[ Answer ]` to reveal; tap `[ Back ]` (or hold Top button) to return to the deck list; tap the top-right status strip to flag; swipe left/right or click side buttons to page multi-page cards.
- **Answer Screen**: Tap the 4 dedicated bottom buttons (**Again / Hard / Good / Easy**) to rate; hold 2nd button for a one-handed **Good** shortcut; hold Top button to return to the deck list.

## Default Reader Controls (Paper Mono)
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
Configured to check GitHub Releases from [`paletochen/crossink-papermono-cards-anki`](https://github.com/paletochen/crossink-papermono-cards-anki/releases) using full CalVer versioning (`v2.1.0.YYYYMMDD.HHMM`) and dual-engine (`esp_http_client` + wolfSSL) fallback.
