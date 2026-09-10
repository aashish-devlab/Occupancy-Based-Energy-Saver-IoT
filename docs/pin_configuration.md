# Pin Configuration

| Component | Signal | ESP8266 Pin | Direction |
|---|---|---:|---|
| HC-SR501 PIR | Motion output | D5 | Digital Input |
| Relay Module | Control input | D1 | Digital Output |
| GL5528 LDR | Analog voltage | A0 | Analog Input |

## Blynk Virtual Pins

| Virtual Pin | Function |
|---|---|
| V1 | Manual light control |
| V2 | Auto/Manual mode |
| V3 | PIR status |
| V4 | Light/relay status |
| V5 | LDR value |
| V6 | Wi-Fi reset/restart |

The relay module used in the prototype is active-LOW.
