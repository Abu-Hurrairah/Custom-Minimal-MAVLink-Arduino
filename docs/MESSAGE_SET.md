# Message Set

## HEARTBEAT

Generated constants:

```text
Message ID       0
Payload length   9
Minimum length   9
CRC extra        50
```

Generated type:

```c
mavlink_heartbeat_t
```

Useful generated functions include:

```c
mavlink_msg_heartbeat_pack()
mavlink_msg_heartbeat_decode()
```

## GLOBAL_POSITION_INT

Generated constants:

```text
Message ID       33
Payload length   28
Minimum length   28
CRC extra        104
```

Generated type:

```c
mavlink_global_position_int_t
```

Useful generated functions include:

```c
mavlink_msg_global_position_int_pack()
mavlink_msg_global_position_int_decode()
```

## Generated dialect metadata

`src/mavlink/minimal/version.h` reports:

```text
Build date               Fri Nov 01 2024
Wire protocol            2.0
Maximum dialect payload  28
```

`src/mavlink/minimal/minimal.h` contains the message CRC table for IDs 0 and 33.
