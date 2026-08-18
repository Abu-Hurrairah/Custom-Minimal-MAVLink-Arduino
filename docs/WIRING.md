# Wiring

The clean examples use an Arduino Mega-style hardware UART.

## Serial roles

```text
Serial  -> PC / Arduino Serial Monitor
Serial1 -> Pixhawk / MAVLink telemetry
```

## Typical Arduino Mega UART1 pins

```text
TX1 = Pin 18
RX1 = Pin 19
```

## Connection

```text
Arduino TX1  -> Pixhawk RX
Arduino RX1  <- Pixhawk TX
Arduino GND  -> Pixhawk GND
```

Example telemetry baud:

```text
57600
```

Check the electrical voltage levels and connector pinout for the exact flight-controller hardware before connecting it.
