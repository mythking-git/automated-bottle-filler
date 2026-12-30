# Load cell bench test

Status on 30 Dec 2026: HX711 soldered and calibrated. Waiting on crimp connectors and insulated mains wiring before going further.

## Wiring

Board: Elegoo UNO R3. HX711 module on a breadboard.

| HX711 | UNO R3 |
|-------|--------|
| VCC   | 5V     |
| GND   | GND    |
| DT    | D3     |
| SCK   | D2     |

The 0 ohm rate link is on the 10 Hz pads.

![Bench wiring](images/bench-wiring.jpg)
![Rate link on the 10 Hz pads](images/hx711-rate-link.jpg)

## Calibration

`calibration_factor` in `firmware/src/main.cpp` is 723.5.

The readings below were taken with the earlier value of 722.0:

| Test weight | Reading          |
|-------------|------------------|
| none        | about 0.5 g      |
| 100 g       | about 100.65 g   |
| 200 g       | about 200.9 g    |

723.5 has no recorded readings here yet.

![100 g test](images/test-100g.jpg)
![200 g test](images/test-200g.jpg)

## Serial commands (115200 baud)

- `t` tares the scale.
- `r` takes 20 readings and prints average, min, max and spread. These are currently truncated to whole grams.
