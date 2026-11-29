# ResQ-Self-Charging-LoRa-SOS-Beacon

## Backstory
Last year, October 28, 2025, Jamaica was hit with the historic Hurricane Melissa. The hurricane brought heavy rains, high winds and great destruction. After the hurricane, many persons were displaced and in need of help and rescue. Due to down cell service, phone lines and cellular communication was not of use. Persons in rural areas most importantly were without help for days onto weeks. If only there was a device that could help these people.....

## The Problem 
When a hurricane or natural disaster hits, cell towers and power can be down for days. People who are trapped or injured can't call for help and rescuers don't know who needs help or where. Rural communities are usually reached last.

## The Solution

![ResQ flowchart](pictures/ResQ%20flowchart.png)

- A button that anyone can use, no phone or app needed.
- It's long range and reaches several kilometers without towers.
- Solar harvesting keeps the battery topped up when the grid is down.
- It includes hardware thermal protection to stop charging when the cell is too hot or too cold.
- Prototype parts are under US$100

## Current status
 
| Part | Status |
|---|---|
| LoRa link between two Wio-E5 boards | Working |
| GPS coordinates from NEO-6M | Working |
| SOS message with coordinates received at the hub side | Working |
| Custom PCB schematic (power, charging, thermal protection) | Designed |
| Custom PCB layout and assembly | In progress |
| Solar charging on hardware | Planned |
| Hub display | Planned |
| Range and battery-life testing | Planned |
| E-paper display for messages back from the hub | Planned |
 
## Prototype hardware
 
| Part | Role |
|---|---|
| 2 × Seeed Wio-E5 mini | LoRa radio, one as the beacon (sender) and one as the hub (receiver) |
| ESP32 Super Mini | Controller on the beacon side |
| NEO-6M GPS module | Position fix |
| OLED display | Shows the received SOS and coordinates |
| Push button | SOS trigger |

## Wiring

### Beacon (sender)

| From | Pin | To | Pin |
|---|---|---|---|
| NEO-6M | TX | ESP32 Super Mini | GPIO 2 (RX) |
| NEO-6M | RX | ESP32 Super Mini | NC |
| NEO-6M | VCC | ESP32 Super Mini | 3V3 |
| NEO-6M | GND | ESP32 Super Mini | GND |
| Wio-E5 mini | TX | ESP32 Super Mini | GPIO 6 (RX) |
| Wio-E5 mini | RX | ESP32 Super Mini | GPIO 7 (TX) |
| Wio-E5 mini | GND | ESP32 Super Mini | GND |
| SOS button | one leg | ESP32 Super Mini | GPIO 1  (internal pull-up) |
| SOS button | other leg | ESP32 Super Mini | GND |

### Hub (receiver)

For the prototype, the hub is a Wio-E5 mini connected to my laptop over USB-C. 
It receives the LoRa packet and prints the SOS message, beacon ID and GPS 
coordinates to the serial monitor. A standalone hub with its own display is 
planned for the Finals.

| From | Pin | To | Pin |
|---|---|---|---|
| Wio-E5 mini | USB-C | Laptop | USB (power + serial) |
 
## Custom PCB design (in progress)
 
The PCB is designed in EasyEDA
 
- **MCU:** STM32U0 low-power microcontroller, so the Wio-E5 can keep its stock firmware
- **Radio:** Seeed Wio-E5 (LoRa)
- **GPS:** u-blox MAX-M10S behind a TPS22919 load switch, so it is only powered for fixes (about once an hour)
- **Battery:** single Li-ion cell
- **Solar charging:** AEM10941 energy harvester with a small solar cell
- **USB-C charging:** BQ25185 charger
- **Power rail:** TPS63900 buck-boost
- **Thermal protection:** TMP390 temperature switch disconnects solar above 42 °C or below 5 °C; a comparator disables USB charging when the cell is too hot
- **Controls:** SOS and MODE buttons and an e-paper display
Schematic: [`hardware/sos-beacon-schematic.pdf`](hardware/sos-beacon-schematic.pdf)
 
## Plans before the Finals
 
1. Finish the PCB layout and order the boards
2. Assemble and test the power section, then solar charging
3. Build the hub display
4. Outdoor range test and battery-life test
5. Add the e-paper display
 
## Tools used
 
EasyEDA (schematic and PCB), Arduino IDE (firmware).
