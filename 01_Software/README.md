# Software

Actual Teensy programs and the files needed to build them live here.

| Location | What it contains |
| --- | --- |
| [Firmware/src/main.cpp](Firmware/src/main.cpp) | Main Teensy program |
| [Firmware/examples](Firmware/examples/) | Separate programs for sensor checks and bench experiments |
| [Firmware/include](Firmware/include/) | Shared C++ helpers, pin assignments, and settings used by the programs |
| [Firmware/platformio.ini](Firmware/platformio.ini) | Board settings and selectable programs for PlatformIO |
| [Documentation](Documentation/) | Software architecture, integration plans, and retained design history |

To build, open **Firmware** as the project folder in VS Code with PlatformIO. The code is under development; see the [repository guide](../README.md) for current status.

## Where should a file go?

- Code that reads a sensor or uses its readings: **Software**.
- Sensor models, datasheets, placement, and calibration instructions: [Sensors](../02_Sensors/).
- Wiring diagrams, power connections, and hardware pin references: [Electrical](../03_Electrical/).
- Test procedures, recorded readings, results, problems, and adjustments: [Testing](../04_Testing/).

Keep reusable test programs in Firmware/examples so PlatformIO can build them. Put their measured results in Testing.
