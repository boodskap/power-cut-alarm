# Power Cut Alarm

A small battery box that beeps when the electricity goes off, beeps again when it is back, and reports both by radio. You can print and build it yourself. A USB phone charger is its feeler, so there is no mains wiring.

| Closed | Battery pack tipped out |
|---|---|
| ![The closed alarm, a flat box with a flash on its lid](docs/images/closed.png) | ![The battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 83 × 81 × 24 mm, plus 1.4 mm where the latch holds on. The charger's cable, which leaves one end, is not drawn.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> Do not rely on it for medical equipment or for anything else where a missed power cut could harm somebody.

## What it does

- **Beeps by itself.** Three beeps a minute after the power goes off, a short one every ten minutes for the first hour, and one long beep when it is back.
- **Reports the cut** to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass it on to [Boodskap](https://boodskap.io), an IoT platform. It can also report to a LoRaWAN gateway instead.
- **Tells how long it lasted.** This also works when everything else at home was off: the news then goes out as soon as the receiver is back.
- **Ignores flickers.** Cuts shorter than a minute make no sound. You can change that time.
- **Keeps its own battery full.** The charger that it watches also charges it. The battery pack still snaps out.

## How it fits together

![Cutaway of the alarm on a table, plugged into a phone charger in a wall socket](docs/images/cutaway.png)

![Exploded view of the alarm with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified: the two stacked radio boards really lie on their side. The spring contacts, the resistor, the screws and the wires inside are not drawn.

## Will the news reach you?

In a power cut the receiver, the Wi-Fi router and the internet box usually go off too. **Then nothing can leave your home until the power is back**, and only the beeps tell you. What you get depends on what stays on:

| What still has power in a cut | At home | On your phone or in Boodskap |
|---|---|---|
| Nothing | Beeps | After the power is back, with how long it lasted |
| Receiver only | Beeps, and the receiver's display and Wi-Fi page | After the power is back |
| Receiver, router and internet box | The same | About a minute after the cut starts, if your provider's line still works |
| A LoRaWAN gateway with its own backup and internet, in range | Beeps | About a minute after the cut starts |

To hear of a cut while you are out, do one of these:

- **You have an inverter:** plug the receiver, the router and the internet box into sockets that the inverter feeds, and the alarm's charger into one that it does **not** feed. Otherwise the alarm never notices a cut.
- **You have none:** a small DC UPS for routers costs about ₹1,100 to ₹2,700. Check that its voltages and plugs fit the router and the internet box. The receiver takes 5 V by USB-C, so a power bank can keep it on if it gives power while it is being charged itself. Not all do.

This project does not send phone messages. In Boodskap you can act on the `power_cut` reading. If a cut could not be reported while it lasted, the first report after it still says `power_cut: true`, together with `mains_on: true` and the length, and the next one says `false`. A rule on `power_cut` therefore works in both cases, only later in the second.

## What it can't tell

- **Why the socket is dead.** A tripped breaker, a switched-off socket, a pulled-out charger and a broken charger all look like a power cut.
- **Other circuits and phases.** It knows about the one socket that it is plugged into.
- **Bad power.** Phone chargers work from about 100 V to 240 V, so it does not notice low voltage, and it does not protect anything.
- **That you heard it.** The beeper is small. It won't wake everybody, and nobody hears it in an empty house.

## Parts and cost

About **₹2,350** before delivery, if you have a spare phone charger and cable. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| Active buzzer board, 3.3 to 5 V ([Robocraze](https://robocraze.com/products/active-buzzer-module)) | 25 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Resistor 1 kΩ, ¼ W | 2 (est.) |
| M2.5 × 8 mm screws: 3 pan head, 4 countersunk | 30 (est.) |
| Only for the [circuit board](#circuit-board): three M2 × 5 mm screws. The board and its parts are priced by the board maker | 10 (est.) |
| Only to fix it to a wall: two 4 mm pan head and two 3.5 mm countersunk screws, with plugs | 20 (est.) |
| About 75 g of PETG or ASA filament | 85 (est.) |
| Wire, heat-shrink tube, foam and mounting tape, small cable tie, epoxy | 170 (est.) |
| USB phone charger with a BIS mark, 5 V, and a USB-C cable with a straight plug | have one, or 250 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

## Printing

> [!TIP]
> Measure the spring contacts, the charger board and the battery cell before you print. Their sellers do not state every size. If yours differ, change `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells vary and swell a little with age. Do not press in a larger one. The slot for the USB cable is 4.2 mm wide: `cable_d` in `case.part.txt`.

Use PETG or ASA with 4 walls and 0.2 mm layers. Nothing needs supports, and the files already lie the right way up. PLA is not a good choice, because the charger gets warm and the latch bends often.

| File in [`hardware/stl`](hardware/stl) | Copies |
|---|---|
| `case.stl`, `lid.stl` | 1 each |
| `pack_shell.stl`, `pack_cover.stl` | 1 each |

[`power_cut_alarm_plate.3mf`](hardware/power_cut_alarm_plate.3mf) holds all four together, and [`power_cut_alarm.step`](hardware/power_cut_alarm.step) is for changing them in a CAD program. The pack is the same as in our other indoor sensors, but this case and lid are wider than theirs. Print one pack first and try its latch: its release was calculated, not tried.

On a wall, use all four screw holes: two behind the pack, and two at the ends of the electronics bay, which go in before the electronics. In a simulation, the case then held a pull of 20 N on its lid with a factor of 8. That is an estimate for the case alone, not a test of a printed one.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

Also as a [PDF to print](docs/wiring_diagram.pdf).

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Phone charger's cable | XIAO's own USB-C socket |
| 1 kΩ resistor | Between the XIAO's 5V and GND |
| Buzzer board VCC, GND | 3V3, GND |
| Buzzer board I/O | D6 |

The chip itself feels whether there are 5 V at its USB socket. The resistor matters: an idle charger can hold its voltage for a good while after the power has gone, and the resistor drains it.

Before you join the two radio boards, cut the XIAO's D0 pin flush with its black strip (the first pin on the left, with the USB socket at the top). This alarm does not use D0, but the radio board has a resistor and a button on it, and we do this on all our sensors.

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

## Circuit board

The pictures of the board are [at the top of this page](#power-cut-alarm).

The board replaces the wiring above and the buzzer board. The radio boards are the same bought ones, and the program does not change.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/power_cut_alarm_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

Everything is in [`hardware/pcb`](hardware/pcb): a KiCad 9 project, and in [`fabrication`](hardware/pcb/fabrication) the files for the board maker, the parts list, the [schematic](hardware/pcb/fabrication/power_cut_alarm_schematic.pdf) and an [assembly drawing](hardware/pcb/fabrication/power_cut_alarm_assembly_drawing.pdf). Order it with 2 layers, 1.6 mm thick, with a lead-free finish. It is 64 × 35 mm and carries no mains voltage.

Compared with the hand wiring, it adds protection against a reversed battery (Q1), switches a plain 3 V buzzer with a transistor (Q2), and leaves D0 unconnected, so no pin has to be cut. R6 is the 1 kΩ resistor that drains the phone charger.

| On the board | What goes there |
|---|---|
| BATTERY (JST PH, 2 pins) | Wires from the spring contacts in the case |
| The XIAO's own USB-C socket | Phone charger's cable. Its plug lies above the empty part of the board |

1. Solder the small parts, or have the board maker do it. Then solder the battery socket and the buzzer.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with these wires through the two inner holes marked + and −. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut everything below the board to 2 mm or less.
3. Solder two rows of 7 pins for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The other way round puts the supply on the wrong pins. Fit the antenna.
4. Before the battery comes near it, check with a meter that BAT+ and GND, and 3V3 and GND, are not joined. Between 5V and GND it should show about 1 kΩ, which is R6, and not a short.
5. Power it from USB alone first, and load the program. Then unplug USB, **check the battery's plus and minus with a meter**, and plug the battery in. From then on, always connect the battery before the phone charger.
6. If the alarm goes on a wall, put the wall screws in first. Then fix the board on the three posts in the case with **M2 × 5 mm** screws. Longer ones can come through the floor.

Not confirmed: the height of the LoRa board's sockets (we assumed 8.5 mm), the thickness of both radio boards, and the pins of your buzzer (7.6 mm apart) and of the SS8550 (1 B, 2 E, 3 C). Measure them before you order.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/power_cut_alarm`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

It should beep once when it starts. If it beeps all the time instead, your buzzer board works the other way round: change `BUZZER_ON` in `config.h` to `HIGH`.

To the alarm, your computer's USB port is a charger too. With a battery connected, it warns a minute after you unplug it from the computer. That is right.

## Putting it together

First load the firmware and try everything on the table.

![Inside of the case: buzzer in front, radio at the right with the USB plug beside it, cable slot in the left wall](docs/images/inside.png)

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
3. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.
4. Charge the pack through its own USB-C socket until the board's light shows that it is full. The XIAO charges with only about 50 mA. Its charger chip gives up after 10 hours, so it can keep a pack full, but not fill an empty one.
5. Solder everything as in the wiring diagram, and insulate every joint.
6. Stick in the buzzer board on foam tape about 2.5 mm thick, level with the small posts in the floor and facing up toward the slots in the lid. Stick in the radio on its side, with its USB socket toward the cable slot. Keep the antenna flat along a wall, away from the battery.
7. Plug the cable into the XIAO, lay it into the slot, and put a cable tie round it just inside the wall, so that it cannot be pulled out. Screw on the lid.
8. Put the pack's two tabs into the slots, and press the other end down until it clicks. The alarm beeps once.
9. Plug the charger into the socket that you want to watch, and leave that socket switched on. Until it has seen the charger once, the alarm stays quiet.

**Try it:** switch the socket off. After about a minute it beeps three times. Switch it on again, and after about ten seconds it gives one long beep.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The alarm has its own card there.
2. Open the card's settings to give it a name and to change its settings.

It reports every ten minutes, and at once when a cut has lasted a minute or ends:

| Name | Meaning |
|---|---|
| `mains_on` | whether the socket has power |
| `power_cut` | a cut is going on, or one has just ended and was not reported before |
| `outage_min` | how long this cut has lasted, or the last one, for a day after it |
| `battery_mv`, `battery_low`, `charging` | its battery |

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 600 | Time between reports |
| `alarm_delay_min` | 1 | Shorter cuts are ignored. More than 1 suits homes with many short cuts |
| `buzzer` | 1 | 0 for no beeps |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO to a computer, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the alarm again.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"alarm_delay_min": 5}`. `{"link": "receiver"}` goes back to the home receiver.

A gateway does not say whether it heard a report. So over LoRaWAN the alarm tells of a cut when it starts, and once more five minutes after the power is back, when the gateway has had time to start.

## Battery

While the power is on, the charger keeps the pack full. In a cut, the alarm should run for **several months** by calculation: at most about 8 mAh a day from about 1500 usable mAh, with the radio trying in vain every ten minutes. This is not measured.

You can also take the pack out and charge it with any USB-C charger: press the button at the pack's end toward the pack, and lift that end. To put it back, tabs in first, then press the other end down until it clicks. Without the pack, the alarm runs from the phone charger and **dies silently when the power goes**. It cannot always tell that the pack is missing, so put it back at once.

> [!WARNING]
> - Charge an empty pack where you can see it, on a hard surface, at room temperature. Its charger board gets warm, so keep the slots open.
> - The pack stays on a charger all the time. Keep the alarm off beds, curtains and paper, and look at the pack every few months. If it bulges or its cover no longer sits flat, stop using it.
> - Do not use a swollen, dented or unprotected cell.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## More cautions

- **Delay.** The warning comes a minute after the cut, plus the seconds that the charger needs to run empty. We have not measured those.
- **A restart forgets.** If the pack is taken out during a cut, that cut is not reported.
- **Dry rooms only.** Keep it away from water, stoves and direct sun.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. Somebody nearby could learn when your power is off. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the power cut alarm and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 200 x 135 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

It is meant as a starting point that a company can take further.

- **Test first:** how fast different chargers run empty; the radio's range from the places where people have sockets; the beeper's loudness; the latch and the contacts over a thousand changes; the real current on battery; what a year on the charger does to the cell.
- **Improve:** one circuit board with its own certified radio module in place of the bought boards, with a charger made for standby use that holds the cell below 4.2 V, which slows its ageing, and reads its temperature. A smaller cell would do, since a few days of backup are enough. Add a louder beeper, a button to silence it, a check that the pack is there, and encryption on the home link. A SIM or NB-IoT version could send the news without any other box.
- **Case:** an injection-moulded, flame-retardant plastic such as UL 94 V-0.
- **Look into, for India:** WPC equipment type approval for the radio, BIS registration for the cell (IS 16046 Part 2) and for the charger if you supply one (IS 13252 or its successor), and the rules for battery and electronic waste. Elsewhere, for example CE with the Radio Equipment Directive, or FCC. UN 38.3 applies to shipping the cells. Rules change, so ask a test laboratory for the current list.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/power_cut_alarm`](firmware/power_cut_alarm) | The program. `power_cut_alarm.ino` and `power_watch.h` are about power cuts. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model in `source`, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
