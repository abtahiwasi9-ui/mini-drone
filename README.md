# Mini drone, built from scratch

A 69 g quadcopter I built in ten days: hand-soldered power board, 3D-printed frame, open-source flight software that I adapted to my own hardware. First hover on December 25, 2026.

![The finished drone](photos/01-finished-drone.jpg)

| | |
|---|---|
| Weight | 69 g with battery |
| Flight computer | Seeed Studio XIAO ESP32-C3 |
| Motion sensor | GY-6500 (MPU-6500) gyroscope and accelerometer, over SPI |
| Motors | 4x 8520 coreless, 75 mm props |
| Motor drivers | 4x AO3400 MOSFETs, each with a 10k pull-down resistor and a 1N5819 flyback diode |
| Battery | 1S LiPo, 450 mAh |
| Frame | 3D-printed PLA |
| Flight software | [Flix](https://github.com/okalachev/flix) by Oleg Kalachev, modified |
| Control | PS5 controller > QGroundControl on a PC > Wi-Fi > drone |

## How it works

The gyro tells the XIAO how the drone is tilting. The XIAO compares that with what the pilot is asking for, then speeds up or slows down each motor to correct it. The XIAO can't power a motor directly, so each one is switched by a MOSFET on the power board.

## Planning

**Budget.** I set a limit of $110. The main parts came to $106.28 before tax ([full list](#parts-and-cost)).

**Weight.** I added up what I had on the scale and the listed weights of the parts that hadn't arrived yet.

| Part | Weight |
|---|---|
| Board, motors, props and connector (on the scale) | 36 g |
| Flight computer (from the listing) | 10 g |
| Battery (from the listing) | 12 g |
| First frame and tray (on the scale) | 6 g |
| **Estimate** | **64 g** |
| **Finished drone** | **69 g** |

The finished drone came out 5 g over the estimate. The stronger v4.1 frame is heavier than the first one, and the estimate didn't include all the wire, glue and zip ties.

| First parts: 36 g | Finished: 69 g |
|---|---|
| ![Weighing the first parts](photos/05-weighing-the-parts.jpg) | ![Weighing the finished drone](photos/14-final-weight.jpg) |

**Thrust.** I estimated the thrust of each motor and prop with the static thrust equation:

```
T = Ct x rho x n^2 x D^4

Ct  = 0.04          thrust coefficient (assumed)
rho = 1.225 kg/m^3  air density
n   = 30,500 rpm / 60 = 508.33 turns per second (assumed speed under load)
D   = 0.075 m       prop diameter

T   = 0.04 x 1.225 x 508.33^2 x 0.075^4
    = 0.40 N, or about 41 g per motor
```

| | |
|---|---|
| Four motors | About 163 g of thrust |
| Finished weight | 69 g |
| Thrust-to-weight ratio | About 2.4 to 1 |

This is a calculation, not a measurement. The thrust coefficient and motor speed are assumptions, so the real thrust could be lower. A drone needs more than 1 to 1 to leave the ground, and the extra is what lets it climb and correct itself.

**Simulation.** While the parts were in the mail, I built the circuit in Tinkered, an online simulator, and tested the layout there before soldering anything. The simulator didn't have my exact parts, so an IRLZ44N MOSFET and an MPU-6050 gyro stood in for the real ones.

| Circuit in the simulator | Schematic |
|---|---|
| ![Breadboard circuit in the simulator](photos/simulator-breadboard.png) | ![Schematic of the circuit](photos/simulator-schematic.png) |

**Orthographic drawing.** After the first CAD model, while I waited for parts, I drew the top, right and front views by hand to work out how everything would stack. I learned orthographic drawing in FSE 100, an engineering class at ASU.

![Orthographic drawing: top, right and front views](photos/orthographic-drawing.png)

**The board layout changed once I had the real parts.** The first plan is on the left. The final one, which I soldered, is on the right.

| First plan | Final plan |
|---|---|
| ![First soldering plan](photos/board-first-plan.png) | ![Final soldering plan](photos/board-soldering-steps.png) |

**The first printed frame (v3)**, showing how it flies and how it prints. The thin, open legs are the part that later broke.

![Frame v3, flying and printing](photos/cad-v3-how-it-flies-and-prints.png)

## Parts and cost

| Part | What I used | Price |
|---|---|---|
| Batteries and USB charger | Blomiky 1S 3.8 V 450 mAh LiPo, 4 pack | $26.99 |
| Motors and props | YoungRC 8520 coreless motors with 75 mm props | $13.99 |
| Flight computer | Seeed Studio XIAO ESP32-C3, pre-soldered | $10.99 |
| Gyroscope | EC Buying GY-6500 (MPU-6500) | $9.99 |
| Board | ElectroCookie solderable breadboards, 5 + 1 mini | $8.89 |
| MOSFET adapters | Cermant SOT23-6 to DIP, 20 pack | $8.49 |
| MOSFETs | Bridgold AO3400, 100 pack | $7.99 |
| Diodes | Yetaida 1N5819, 100 pack | $6.99 |
| Battery connectors | Dirvcp JST-PH 2.0 cables, 20 pack | $6.99 |
| Resistors | California JOS 10k, 100 pack | $4.97 |
| **Total** | | **$106.28** |

These are the Amazon prices from December 2026, before tax. Most came in packs, so there are plenty of spares. It doesn't include the 22 AWG wire, M2 screws, foam tape, zip ties or the frame, which a friend printed.

## The build

**Power board.** The MOSFETs are about 3 mm wide, so I soldered each one to an adapter first and tested it with a multimeter before it went on the board.

| | |
|---|---|
| ![MOSFET on its adapter](photos/02-mosfet-soldered-by-hand.jpg) | ![Front of the power board](photos/03-power-board-front.jpg) |
| ![Wiring on the back](photos/04-power-board-wiring.jpg) | ![Wiring plan](photos/board-wiring-plan.png) |

**Stack.** The frame sits on top of the board, the battery hangs under a printed tray, and the XIAO and gyro sit on top.

![Exploded view](photos/cad-exploded-view.png)

**Motor layout** (USB end is the front, seen from above)

| Corner | XIAO pin | Spin |
|---|---|---|
| Front left | D1 | Counterclockwise |
| Front right | D2 | Clockwise |
| Rear left | D3 | Clockwise |
| Rear right | D10 | Counterclockwise |

## What went wrong, and how it got fixed

### 1. The first printed frame broke
The v3 motor holders were loose, the thin legs snapped, and the M2 screws didn't fit. I also broke a motor holder by forcing a motor in.

**Fix:** a redesign. In v4 each motor holder continues to the ground as one closed tube, so the holder is also the leg. By calculation that is about 7 times stronger at its weakest point. The arms got ribs, and the screw holes became 1.9 mm. After a friend's feedback, v4.1 rounded every joint.

| v3: open, loose holder | v4 to v4.1 |
|---|---|
| ![v3 motor holder](photos/07-v3-loose-motor-holder.jpg) | ![v4 and v4.1 joints](photos/cad-v4-vs-v4.1-joint.png) |

### 2. The new frame had its own mistake
The wire slit was on the outside of each leg, so the motor wires were too short to reach the board.

**Fix:** instead of asking for a third print, I melted a hole through the inner side of each leg with a soldering iron and pulled the wires through.

![Motor wires through the leg](photos/11-motor-wires-through-the-leg.jpg)

### 3. The gyro wires kept breaking off
Thin jumper wires kept snapping off the gyro.

**Fix:** replaced all of them with 22 AWG wire and mounted the gyro on foam tape.

![Gyro with the old jumper wires](photos/10-gyro-with-jumper-wires.jpg)

### 4. The motors ended up on the wrong corners
The motor test showed that left and right were swapped compared with the plan, and the spin directions were the opposite of what Flix expects. Flown like that, it would have been out of control.

**Fix:** in code, not with solder. I remapped the pins and flipped the yaw signs in the motor mixer.

### 5. The gyro was crooked
It read a 3 degree lean on a level table, which would have made the drone drift. Measuring it, then turning the drone around and measuring again, separated the table's tilt from the gyro's.

**Fix:** corrected in the settings, down to about 0.3 degrees.

### 6. The antenna could have hit the props
With the props on, the antenna stood higher than the blades.

**Fix:** moved it down beside the battery, tied down every loose wire, and checked the signal from about 15 feet away.

![Antenna too close to the props](photos/13-antenna-too-close-to-props.jpg)

### 7. Letting go of the stick made it fall
The drone has no height sensor, so releasing the throttle cut the power and it slammed into the floor.

**Fix:** a soft landing feature in the firmware. In flight it estimates how much power hovering takes. When the stick is released, it holds slightly less than that so the drone sinks gently, then winds down when it feels the ground. In simulation, the landing speed from 1 m dropped from 3.7 to about 1.3 m/s.

### 8. It wobbled in the air
The flight recordings showed the drone rocking about 4 times a second. The self-leveling was too strong for these motors and props, so it kept overcorrecting.

**Fix:** I measured how the motors responded from the recordings, then chose new control settings in simulation. The next step is to record a flight with them and compare.

![Wobble recorded in flight](photos/wobble-chart.png)

### 9. I drained a battery in the middle of a flight
There is no battery gauge. The voltage fell to 2.7 V, the XIAO shut off, and the connection dropped.

**Fix:** a 2 minute flight timer, and a voltage check after every flight. A battery monitor is on the list.

## What I learned

- Test every part before it goes on the board. Finding one bad joint in a finished board is much harder.
- Fix a problem in the cheapest place. The swapped motors took a few lines of code instead of hours of resoldering.
- Measure before changing anything. The wobble felt random until the recording showed one clear frequency.
- A design isn't finished until someone tries to assemble it.

## Next steps

- Record a flight with the new control settings and compare the wobble
- Trim out the remaining drift
- Add a battery voltage monitor
- Add a downward distance sensor so it can hold its height

## What's in this repository

| Folder | Contents |
|---|---|
| `cad/` | Frame v4.1, battery tray (STEP), full assembly (zipped STEP), the print file (3MF), and older versions |
| `firmware/` | The three Flix files I changed, and `changes.patch` showing every change |
| `test-sketches/` | Arduino tests for the motors and the gyro |
| `flight-data/` | The recorded wobble as a CSV |
| `photos/` | Build photos and diagrams |

**To build the firmware:** download Flix at commit `b4ccba2`, replace the three files in its `flix/` folder with the ones in `firmware/`, and compile for the XIAO ESP32-C3. The motor order and spin directions are specific to this drone, so test yours with the **props off** first.

## Credits

- [Flix](https://github.com/okalachev/flix) by Oleg Kalachev is the flight software this project builds on. The files in `firmware/` are modified copies of his work.
- A friend printed the frames and suggested the rounded joints.
- I used Claude (AI) as an engineering assistant for the CAD models, the firmware changes, the flight data analysis and debugging. I did the weight and thrust estimates, circuit simulation, orthographic drawing, soldering, assembly, testing and flying.
