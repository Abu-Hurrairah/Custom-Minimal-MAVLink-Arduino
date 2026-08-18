<div align="center">

# Custom Minimal MAVLink Arduino

### A compact MAVLink 2.0 C header set for Arduino focused on HEARTBEAT and GLOBAL_POSITION_INT

[![MAVLink](https://img.shields.io/badge/MAVLink-2.0-1f6feb?style=for-the-badge)](#)
[![Arduino](https://img.shields.io/badge/Arduino-Compatible-00878F?style=for-the-badge&logo=arduino&logoColor=white)](#)
[![Messages](https://img.shields.io/badge/Messages-2-0f172a?style=for-the-badge)](#)
[![Protocol](https://img.shields.io/badge/Wire%20Protocol-2.0-334155?style=for-the-badge)](#)

</div>

---

## Project overview

This repository packages a **custom minimal MAVLink message set** that was created for Arduino/Pixhawk telemetry experiments.

The original archive contains:

```text
custom XML definition
        |
        v
generated MAVLink C headers
        |
        v
Arduino sketch integration
        |
        v
HEARTBEAT + GLOBAL_POSITION_INT
```

The custom XML contains only two message declarations:

```xml
<?xml version="1.0"?>
<mavlink>
  <include>common.xml</include>
  <messages>
    <message id="0" name="HEARTBEAT"/>
    <message id="33" name="GLOBAL_POSITION_INT"/>
  </messages>
</mavlink>
```

The generated output found with the project contains message headers for exactly:

```text
HEARTBEAT
GLOBAL_POSITION_INT
```

This makes the repository useful as a compact MAVLink learning and telemetry package instead of carrying a much larger generated dialect into a small Arduino experiment.

---

## What is original and what is cleaned

The following files are preserved from the Arduino archive:

```text
dialect/minimal.xml
src/mavlink/
legacy/sketch_nov1a_original.ino
```

The generated MAVLink files report:

```text
Build date                 Fri Nov 01 2024
Wire protocol version      2.0
Maximum dialect payload    28 bytes
```

The original November sketch contains an earlier commented integration using the custom MAVLink library and later manual parsing experiments.

The two examples under `examples/` are cleaner integrations prepared around the same custom generated headers.

The generated MAVLink implementation itself is generated protocol code; this repository does not present those generated headers as a handwritten reimplementation of MAVLink.

---

## Architecture

```mermaid
flowchart LR
    XML["minimal.xml<br/>HEARTBEAT + GLOBAL_POSITION_INT"]
    GEN["Generated MAVLink C headers"]
    MCU["Arduino / C++ application"]
    UART["Serial telemetry"]
    PX["Pixhawk / MAVLink endpoint"]

    XML --> GEN
    GEN --> MCU
    MCU <--> UART
    UART <--> PX
```

---

## Message set

| Message | ID | Payload length | CRC extra | Purpose |
|---|---:|---:|---:|---|
| `HEARTBEAT` | `0` | `9` bytes | `50` | Basic system presence/status |
| `GLOBAL_POSITION_INT` | `33` | `28` bytes | `104` | Global position, altitude, velocity and heading |

These values are taken directly from the generated headers included in this repository.

---

## Generated library layout

```text
src/
└── mavlink/
    ├── checksum.h
    ├── mavlink_conversions.h
    ├── mavlink_get_info.h
    ├── mavlink_helpers.h
    ├── mavlink_sha256.h
    ├── mavlink_types.h
    ├── protocol.h
    └── minimal/
        ├── mavlink.h
        ├── minimal.h
        ├── mavlink_msg_heartbeat.h
        ├── mavlink_msg_global_position_int.h
        ├── testsuite.h
        └── version.h
```

The application include is:

```cpp
#include <mavlink/minimal/mavlink.h>
```

---

## Receive telemetry example

The receiver example is designed for an Arduino Mega-style board with:

```text
Serial     -> PC debug output
Serial1    -> Pixhawk telemetry
Baud       -> 57600 for telemetry
```

Core parsing flow:

```cpp
mavlink_message_t message;
mavlink_status_t status;

while (Serial1.available() > 0)
{
    uint8_t byte_in = (uint8_t)Serial1.read();

    if (mavlink_parse_char(
            MAVLINK_COMM_0,
            byte_in,
            &message,
            &status))
    {
        // Decode supported message
    }
}
```

When message ID `0` is received:

```cpp
mavlink_heartbeat_t heartbeat;
mavlink_msg_heartbeat_decode(
    &message,
    &heartbeat
);
```

When message ID `33` is received:

```cpp
mavlink_global_position_int_t position;
mavlink_msg_global_position_int_decode(
    &message,
    &position
);
```

Full example:

```text
examples/ReceiveHeartbeatAndPosition/
```

---

## Transmit telemetry example

A second example demonstrates how the generated message-specific functions can also create packets.

Flow:

```text
Arduino values
      |
      v
mavlink_msg_heartbeat_pack()
or
mavlink_msg_global_position_int_pack()
      |
      v
mavlink_msg_to_send_buffer()
      |
      v
Serial1.write()
```

Full example:

```text
examples/TransmitHeartbeatAndPosition/
```

---

## Arduino Mega wiring

For a typical Arduino Mega hardware UART connection:

| Arduino Mega | Pixhawk telemetry |
|---|---|
| `TX1 / Pin 18` | `RX` |
| `RX1 / Pin 19` | `TX` |
| `GND` | `GND` |

Telemetry baud used by the examples:

```text
57600
```

Do not power flight-controller hardware from an Arduino pin unless the electrical requirements of the exact hardware are known.

---

## Installation

### Option 1 — Arduino library ZIP

Use the repository ZIP with:

```text
Arduino IDE
Sketch
Include Library
Add .ZIP Library
```

Then include:

```cpp
#include <mavlink/minimal/mavlink.h>
```

### Option 2 — Manual installation

Copy the repository into the Arduino libraries directory, or copy the `src/mavlink` directory into an Arduino library project that is on the compiler include path.

Detailed instructions:

```text
INSTALLATION.md
```

---

## Repository structure

```text
Custom-Minimal-MAVLink-Arduino/
|
├── README.md
├── GITHUB_SETUP.md
├── INSTALLATION.md
├── library.properties
├── keywords.txt
├── .gitignore
|
├── dialect/
│   └── minimal.xml
|
├── src/
│   └── mavlink/
│       ├── protocol.h
│       ├── checksum.h
│       ├── mavlink_helpers.h
│       └── minimal/
│           ├── mavlink.h
│           ├── minimal.h
│           ├── mavlink_msg_heartbeat.h
│           └── mavlink_msg_global_position_int.h
|
├── examples/
│   ├── ReceiveHeartbeatAndPosition/
│   │   └── ReceiveHeartbeatAndPosition.ino
│   └── TransmitHeartbeatAndPosition/
│       └── TransmitHeartbeatAndPosition.ino
|
├── legacy/
│   └── sketch_nov1a_original.ino
|
├── tests/
│   └── header_compile_test.cpp
|
├── docs/
│   ├── ORIGINAL_SOURCE_NOTE.md
│   ├── MESSAGE_SET.md
│   ├── GENERATION_NOTES.md
│   └── WIRING.md
|
└── .github/
    └── workflows/
        └── header-smoke-test.yml
```

---

## Header smoke test

The repository includes a small host-side C++ compile test.

It verifies that the generated headers can:

```text
include the minimal dialect
pack HEARTBEAT
decode HEARTBEAT
pack GLOBAL_POSITION_INT
decode GLOBAL_POSITION_INT
```

The same test is configured as a GitHub Actions workflow.

This test checks the generated header API. It is not a substitute for a live Arduino/Pixhawk hardware run.

---

## Why keep a minimal message set

A reduced generated message set is useful when the application only needs a small part of MAVLink.

For this project the important development path is:

```text
select required messages
        |
        v
generate compact headers
        |
        v
include only needed message API
        |
        v
receive / decode telemetry
```

It also makes it easier to study the generated structures, CRC values, payload sizes and encode/decode functions without navigating a large full dialect.

---

## Regenerating the headers

The historical generator command was not stored in the Arduino archive.

The included XML references:

```xml
<include>common.xml</include>
```

so regeneration requires a MAVLink definitions environment where `common.xml` can be resolved.

The preserved generated headers are already usable without regenerating them.

See:

```text
docs/GENERATION_NOTES.md
```

for a clean regeneration workflow.

---

## Technologies demonstrated

```text
Arduino
Embedded C / C++
MAVLink 2.0
Custom MAVLink message selection
Generated protocol headers
Serial / UART
Pixhawk telemetry
HEARTBEAT
GLOBAL_POSITION_INT
Packet parsing
Message decoding
Message packing
```

---

## Source attribution

The generated protocol headers were produced using MAVLink tooling and follow MAVLink's generated C API structure.

The custom project contribution represented here is the selected minimal message definition, generated subset organization, Arduino integration and telemetry examples.

No repository-wide license is added by default. Review the applicable upstream MAVLink licensing terms before redistribution or relicensing of generated/upstream-derived code.
