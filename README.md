# Bitcoin Talking Clock

A bedside clock you can read across the room. Tap the time to hear the date, the Bitcoin price and how many blocks remain until the next halving.

![Bitcoin Talking Clock in landscape at 08:42 on Wednesday, 23 December, with large white digits and a pale blue colon](images/clock.png)

**[Download firmware](https://github.com/pawlo74/Bitcoin-Talking-Clock/releases/latest)** · [Installation](#installation) · [LVGL screen capture](images/lvgl.png) · [Announcement logic](logic/)

## What you hear

A soft chime opens each announcement. The speaker reads the 24-hour time, weekday, date and day of the year in English. Turn on **BTC/USD** to add the latest dollar price and the countdown to the next Bitcoin halving.

> It’s twenty hours eleven minutes on Wednesday, the twenty-third of December. It’s day three hundred and fifty-seven of the year. Bitcoin price is forty-seven thousand one hundred seven dollars. Blocks remaining until the next Bitcoin halving… sixty-eight thousand six hundred and fifty-nine.

A short pause separates the price from the halving announcement. The block count comes last. The figures above are examples. The clock fetches fresh values when it speaks. The screen stays focused on the time and date.

## Using the clock

| Action | Result |
| --- | --- |
| Tap the digits | Hear an announcement immediately after the clock has synced |
| Press and hold the date | Open System settings, including Wi-Fi and brightness |
| Select **Every** | Cycle through 15, 30 or 60 minutes, or turn automatic announcements off |
| Enable **Quiet** | Silence automatic announcements from 22:00 to 07:00 UK time |
| Adjust **Volume** and tap **Test** | Preview the voice through the connected speaker |
| Toggle **Chime** | Enable or disable the opening bell |
| Toggle **BTC/USD** | Enable or disable both Bitcoin updates |

The clock follows **Europe/London** with automatic GMT/BST changes. Voice clips and the chime play locally. The date counter includes leap days. The clock waits for time synchronization before speaking so it cannot announce a placeholder time on startup.

## Hardware

- Waveshare **ESP32-P4-WIFI6-Touch-LCD-4.3**, 32 MB flash, **PRE_REV3** build tested on P4 revision 1.3
- ST7701 display and GT911 touch, 800 × 480 landscape
- ESP32-C6 with compatible ESP-Hosted firmware over SDIO
- Speaker connected to the board’s speaker output, ES8311 audio codec

Built with ESP-IDF 5.5.5 and LVGL 9.5.0. This build targets the 4.3-inch board above. Check the chip revision before flashing.

## Installation

Download the ZIP from [Releases](https://github.com/pawlo74/Bitcoin-Talking-Clock/releases/latest) and extract it. Install [esptool](https://docs.espressif.com/projects/esptool/en/latest/esp32p4/installation.html) 5.x. Run the commands from the extracted **firmware** folder. Replace COM7 with your board’s port.

1. With power off, connect the speaker. Connect the board through USB-OTG using a data cable.
2. Hold BOOT, press and release RESET, then release BOOT.
3. Identify the board and back up any existing firmware before writing. Keep your backup private as it can contain saved settings.

```sh
python -m esptool --chip esp32p4 --port COM7 flash-id
python -m esptool --chip esp32p4 --port COM7 read-flash 0 ALL backup.bin
```

4. Compare the files against [SHA256SUMS](firmware/SHA256SUMS). Enter BOOT mode again if needed. **Choose one command** below.

### First installation

This replaces the P4 bootloader, partition table and application. Use a dedicated board. Back up any existing data first because the new partition layout may make it inaccessible.

```sh
python -m esptool --chip esp32p4 --port COM7 write-flash --flash-mode dio --flash-freq 80m --flash-size 32MB 0x2000 bootloader.bin 0x8000 partition-table.bin 0x10000 Bitcoin-Talking-Clock-P4.bin
```

### Updating an existing installation

Use this shorter command only if the matching bootloader and partition table are already installed, with the 14 MiB factory app at 0x10000.

```sh
python -m esptool --chip esp32p4 --port COM7 write-flash 0x10000 Bitcoin-Talking-Clock-P4.bin
```

Both commands target the P4 only. Neither updates the C6. The application update was tested on the reference clock. The full installation command uses the build’s flash offsets and has not been tested on a second blank board.

### First start

Press RESET if necessary. Hold the date area, open **Wi-Fi → Scan**, choose a network and enter its password on the touchscreen. Select **Remember password** to reconnect after power loss. Wait for the clock to sync, then tap the digits. For a quiet first test, start at low volume.

## Where the numbers come from

The clock uses SNTP for time. With BTC/USD enabled, it can also use the HTTPS date from Bitstamp as a fallback. It rounds the [Bitstamp BTC/USD last trade](https://www.bitstamp.net/api/v2/ticker/btcusd/) to the nearest dollar and reads the [Blockstream tip height](https://blockstream.info/api/blocks/tip/height). The countdown follows the Bitcoin mainnet interval of 210,000 blocks. It resets at the halving block. Missing or stale data is skipped.

## Credits and distribution

**Powered by [ForgeUI](https://github.com/RTechAI/ForgeUI-P4-Live_Weather) by Scott Forster.** Hardware support from [Waveshare](https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-4.3), Espressif and LVGL. English speech and chime created with Sound.

This repository distributes compiled firmware, screenshots and independent announcement logic with tests. The [ForgeUI license](notices/ForgeUI.txt) permits firmware distribution and requires written permission to redistribute ForgeUI source. The framework source is excluded, so this repository cannot rebuild the complete firmware on its own. See [third-party notices](notices/) for component licenses.
