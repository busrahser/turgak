# TURGAK

Offline perimeter security node built on ESP32-S3.
TURGAK means "night watch" in Old Turkic.

The goal is a low-cost sensor node that detects intrusion without any network
connection and raises a local alarm. The firmware is written against a small set
of numbered requirements, and each one is meant to be traceable to code and tests.

**Status:** in development (sensor bring-up done, state machine in progress)

## Hardware

| Part | Pin | Notes |
|---|---|---|
| ESP32-S3-DevKitC-1 (N16R8) | - | Arduino framework, PlatformIO |
| PIR (HC-SR501) | GPIO7 | 5 V supply, output read with internal pulldown |
| HC-SR04 ultrasonic | GPIO15 / GPIO16 | planned, ECHO through voltage divider (5 V -> 3.3 V) |
| LDR + 10k divider | GPIO6 | 12-bit ADC |
| Push button | GPIO5 | arm / disarm, internal pullup |
| LED | GPIO4 | status |
| Buzzer | - | planned |

## Requirements

| ID | Requirement |
|---|---|
| REQ-001 | When armed, PIR motion followed by an ultrasonic reading < 100 cm within 3 s triggers ALARM |
| REQ-002 | A single sensor alone never triggers ALARM |
| REQ-003 | A single sensor trigger enters WARNING (LED + log, no buzzer) |
| REQ-004 | A light increase above threshold within 2 s counts as a trigger |
| REQ-005 | Slow light changes (e.g. sunrise) are not triggers |
| REQ-006 | Only the button can arm or disarm the system |
| REQ-007 | ALARM is latching and ends only with button acknowledgement |
| REQ-008 | Buzzer stops after 60 s, LED keeps blinking until acknowledged |
| REQ-009 | A new trigger during ALARM restarts the buzzer |

## Build

```
pio run
pio run -t upload
pio device monitor -b 115200
```

## Notes from bring-up

- A floating PIR input produced false motion events. Fixed with `INPUT_PULLDOWN`.
- The breadboard power rails are split in the middle. The PIR was on the
  unpowered half for a while.
- HC-SR501 has roughly 2.5 s of blocking time after each detection.
  This is one reason REQ-001 uses a 3 s window.