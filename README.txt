======================================================================================================================================================
README - Asset Tracker Simulation Assignment
======================================================================================================================================================

Author: Anis Mulla  
Toolchain: MinGW (GCC), Visual Studio Code (Windows)  
Debugger: GDB (Configured with launch.json)  
Submission Contents:
 - main.c
 - asset_tracker.h
 - asset_tracker.c (static API implementation)
 - README.txt
 - Screenshot (simulation output)
 - [Optional] launch.json (for VSCode debug configuration)

========================================================================================================================================================
1. Project Overview
========================================================================================================================================================

This C program simulates a software-only Asset Tracking device. The program:
 - Generates random temperature and GPS (latitude, longitude) values.
 - Encodes this sensor data into a compact binary payload using the provided API (`encode_payload`).
 - Displays the payload in hex-encoded format.
 - (Bonus) Parses simulated server "downlink" messages using the provided API (`parse_downlink`) to extract updated reporting intervals.

No hardware is required. It runs using standard GCC-based toolchains.

========================================================================================================================================================
2. Compilation Instructions
========================================================================================================================================================

If you're using GCC:
```bash
gcc main.c asset_tracker.c -o asset_tracker_app

To run the executable:
bash
Copy code
./asset_tracker_app.exe

If you're using make (optional and if available):
bash
Copy code
make
./asset_tracker_app.exe

========================================================================================================================================================
3. Functional Description
========================================================================================================================================================
The program does the following:

Randomly generates temperature, latitude, and longitude:

Temperature range: -20.0°C to +50.0°C

Latitude range: -90.000000 to +90.000000

Longitude range: -180.000000 to +180.000000

Encodes this data into a 10-byte payload using:

Temperature: 2 bytes (scaled by 10)

Latitude: 4 bytes (scaled by 1,000,000)

Longitude: 4 bytes (scaled by 1,000,000)

Converts the payload into a hex string and prints it.

Decodes the same payload (when DEBUG is enabled) and prints the reconstructed values.

Simulates server downlink message parsing by accepting hex-encoded strings and extracting a reporting interval in seconds.

========================================================================================================================================================
4. Output Example
========================================================================================================================================================

Generated Sensor Data:
  Temperature: 15.32°C
  Latitude:    21.342344
  Longitude:   77.543322

Encoded Payload (Hex): 0054020A72E8B914F732

[DEBUG] Decoded Payload Structure:
  Temperature: 0054 → 84 → 8.4°C
  Latitude:    020A72E8 → 34124520 → 34.124520
  Longitude:   B914F732 → -119437230 → -119.437230

--- Downlink Command Parsing ---
Downlink [1]: "01020304"
  Parsed interval: 60 seconds

Downlink [2]: "000000FF"
  Parsed interval: 255 seconds

Downlink [3]: "INVALID"
  ERROR: Invalid downlink format

Downlink [4]: "0102"
  Parsed interval: 30 seconds

Downlink [5]: "00000001"
  Parsed interval: 1 seconds

Downlink [6]: "00000384"
  Parsed interval: 900 seconds

Downlink [7]: "FFFFFFFF"
  ERROR: Invalid downlink format

==============================================================================================================================================
5. Edge Cases & Test Cases Handled
==============================================================================================================================================
✔️ Valid Payload
✔️ Max/Min GPS and Temperature Ranges
✔️ Invalid Hex String Handling (e.g. "INVALID")
✔️ Short Payloads (e.g. "0102")
✔️ Large Interval Hex Values
✔️ Empty or NULL checks in encode/decode

================================================================================================================================================
6. Notes
================================================================================================================================================
Code is modular, separated into .c and .h files

Uses standard C libraries only (portable across platforms)

No external dependencies

Designed to work fully with just GCC and GDB

Debugging is optional and controlled with #define DEBUG

=================================================================================================================================================
7. Contact / Submission Notes
=================================================================================================================================================
This project is submitted for the Embedded Software Engineer role.
As per instructions, no resume is included.

All outputs tested using VS Code + MinGW on Windows 10.

Thank you!

— Anis Mulla