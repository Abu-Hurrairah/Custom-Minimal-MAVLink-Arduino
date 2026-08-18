# Installation

## Arduino IDE ZIP installation

The repository follows an Arduino-library-compatible layout:

```text
library.properties
src/
examples/
```

To install:

1. Download the repository as a ZIP.
2. Open Arduino IDE.
3. Select:

```text
Sketch -> Include Library -> Add .ZIP Library
```

4. Select the ZIP.
5. Open one of the examples.

Include the generated headers with:

```cpp
#include <mavlink/minimal/mavlink.h>
```

## Manual installation

Copy the repository folder into:

```text
Documents/Arduino/libraries/
```

A simple library folder name is:

```text
CustomMinimalMAVLinkArduino
```

Restart Arduino IDE after copying it.

## Arduino Mega serial setup

The examples use:

```text
Serial  = USB/debug console
Serial1 = Pixhawk telemetry
```

Default example baud rates:

```text
Serial debug    115200
Serial1 MAVLink 57600
```

Typical Mega UART pins:

```text
TX1 = Pin 18
RX1 = Pin 19
```

## Other Arduino boards

Boards with only one hardware UART may need:

- another hardware serial interface;
- a different serial-port name;
- or a different architecture-specific serial solution.

Change:

```cpp
#define MAVLINK_SERIAL Serial1
```

to match the target board.
