# Testing and Results

The prototype was physically assembled and tested using the ESP8266 NodeMCU,
HC-SR501 PIR sensor, GL5528 LDR, relay module, and lighting load.

## Test Cases

| Test | Condition | Expected Result | Result |
|---|---|---|---|
| 1 | Motion + dark environment | Light turns ON | Passed |
| 2 | No recent motion | Light turns OFF | Passed |
| 3 | Motion + sufficient ambient light | Light remains OFF | Passed |
| 4 | Manual mode + ON command | Light turns ON | Passed |
| 5 | Manual mode + OFF command | Light turns OFF | Passed |
| 6 | Blynk monitoring | Sensor/relay status updates | Passed |
| 7 | Wi-Fi configuration | ESP8266 connects through WiFiManager | Passed |

## Notes

The LDR threshold and PIR timing were tuned during prototype testing.

The current firmware uses an LDR threshold of 450 and a motion hold
period of 2000 ms. These values are configurable in the firmware and
may require recalibration depending on sensor placement and environment.
