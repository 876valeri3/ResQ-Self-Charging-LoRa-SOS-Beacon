# ResQ: Self-Charging LoRa SOS Beacon

**Caribbean STEM Olympiads 2027 · Robotics & Electronics Systems · Electronics Systems · Team RCK Labs**

## Backstory
Last year, on October 28, 2025, Jamaica was hit by the historic Hurricane Melissa. The hurricane brought heavy rain, high winds and great destruction. Afterwards, many people were displaced and in need of help and rescue. With cell service down, phones were of no use. People in rural areas especially were without help for days, even weeks. If only there was a device that could help these people...

## The Problem
When a hurricane or natural disaster hits, cell towers and power can be down for days. People who are trapped or injured can't call for help, and rescuers don't know who needs help or where. Rural communities are usually reached last.

## The Solution

![ResQ flowchart](pictures/ResQ%20flowchart.png)

- One button that anyone can use, with no phone or app needed.
- Long range: LoRa reaches several kilometres without cell towers.
- Solar harvesting keeps the battery topped up when the grid is down.
- Hardware thermal protection stops charging when the cell is too hot or too cold.
- Prototype parts cost about **US$61**; the full custom design is about **US$248**. No subscription.

## Current status

| Part | Status |
|---|---|
| LoRa link between two Wio-E5 boards | Working |
| GPS coordinates from NEO-6M | Working |
| SOS message with coordinates received at the hub | Working |
| Custom PCB schematic (power, charging, thermal protection) | Designed |
| Custom PCB layout | First draft done |
| PCB ordering and assembly | Planned |
| Solar charging on hardware | Planned |
| Standalone hub with display | Planned |
| Range and battery-life testing | Planned |

## Prototype photos

**Full prototype: beacon (breadboard) and hub (Wio-E5 on USB-C)**
![Full prototype setup](hardware/prototype%20photos/SOS%20beacon%20setup.jpeg)

**Beacon sending an SOS. The onboard LED blinks green when the message is sent.**
![Beacon sending SOS](hardware/prototype%20photos/Beacon%20sending%20SOS%20message.jpeg)

**Hub receiving the SOS packet on the laptop serial monitor.** The packet is sent as hex; `534F532C4E4F464958` decodes to `SOS,NOFIX` (this test was indoors, before the GPS had a fix. Outdoors it sends latitude and longitude, as shown in the video).
![Hub serial monitor receiving SOS](hardware/prototype%20photos/Hub%20serial%20monitor%20receiving%20SOS.jpg)

**NEO-6M GPS module with patch antenna**
![NEO-6M GPS module](hardware/prototype%20photos/NEO-6M%20GPS%20module.jpeg)

**0.96" SSD1306 OLED display (shows GPS fix status on the beacon)**
![OLED display](hardware/prototype%20photos/OLED%20display.jpeg)

## Prototype hardware

| Part | Role |
|---|---|
| Seeed XIAO RA4M1 | Microcontroller on the beacon |
| 2 × Seeed Wio-E5 mini | LoRa radio: one on the beacon (sender), one as the hub (receiver) |
| NEO-6M GPS module + antenna | Position fix |
| SSD1306 OLED display | Shows GPS fix status and send result |
| Push button | SOS trigger |

## Wiring

### Beacon (sender)

| From | Pin | To | Pin |
|---|---|---|---|
| NEO-6M | TX | XIAO RA4M1 | D2 (SoftwareSerial RX) |
| NEO-6M | RX | XIAO RA4M1 | D3 (optional) |
| NEO-6M | VCC / GND | XIAO RA4M1 | 3V3 / GND |
| Wio-E5 mini | TX | XIAO RA4M1 | D7 (Serial1 RX) |
| Wio-E5 mini | RX | XIAO RA4M1 | D6 (Serial1 TX) |
| Wio-E5 mini | GND | XIAO RA4M1 | GND |
| OLED | SDA / SCL | XIAO RA4M1 | D4 / D5 |
| OLED | VCC / GND | XIAO RA4M1 | 3V3 / GND |
| SOS button | one leg | XIAO RA4M1 | D1 (internal pull-up) |
| SOS button | other leg | XIAO RA4M1 | GND |

### Hub (receiver)

For the prototype, the hub is a Wio-E5 mini connected to a laptop over USB-C. The Wio-E5 is put in LoRa receive mode with AT commands (`AT+MODE=TEST`, `AT+TEST=RFCFG,915,SF7,125,12,15,14,ON,OFF,OFF`, `AT+TEST=RXLRPKT`) and it prints each received SOS packet to the serial monitor. A standalone hub with its own display is planned for the finals.

## Firmware

- [`ResQ - controller mcu sketch V1.ino`](firmware/ResQ%20-%20controller%20mcu%20sketch%20V1/ResQ%20-%20controller%20mcu%20sketch%20V1.ino): beacon sketch (Arduino IDE). Waits for the SOS button, reads GPS, sends `SOS,<lat>,<lon>` over LoRa, and blinks the onboard LED green (sent) or red (failed). Coordinates are rounded to 2 decimal places (about 1 km) for privacy.

## Custom PCB design (in progress)

Designed in EasyEDA. Schematic: [`hardware/ResQ SOS Beacon Schematic.pdf`](hardware/ResQ%20SOS%20Beacon%20Schematic.pdf)

![ResQ schematic](pictures/SCH_ResQ%20SOS%20Beacon.png)
 
**First draft of the PCB layout (3D render, front):** LoRa and GPS modules, SOS and MODE buttons, status LEDs
![PCB render front](hardware/PCB/render/PCB%20front%20render%20v1.jpeg)
 
**Back:** power system and battery pads
![PCB render back](hardware/PCB/render/PCB%20back%20render%20v1.jpeg)

- **MCU:** STM32U031 low-power microcontroller (the Wio-E5 keeps its stock AT firmware)
- **Radio:** Seeed Wio-E5 (LoRa)
- **GPS:** u-blox MAX-M10S behind a TPS22919 load switch, so it is only powered during fixes
- **Battery:** single Li-ion/LiPo cell
- **Solar charging:** AEM10941 energy harvester with a small solar cell
- **USB-C charging:** BQ25185 charger
- **Power rail:** TPS63900 buck-boost
- **Thermal protection:** TMP390 temperature switch disconnects solar charging above 42 °C or below 5 °C; solar is cut off while USB is plugged in
- **Controls and output:** SOS and MODE buttons, buzzer, e-paper display connector

## Plans before the Finals

1. Finish the PCB layout, order the boards and assemble them
2. Test the power section, then solar charging
3. Build a standalone hub with a display
4. Outdoor range test and battery-life test

## Tools used

EasyEDA (schematic and PCB), Arduino IDE (firmware). Claude (Anthropic) was used to help review the schematic and board design and edit the video.
