# Original Source Note

The custom MAVLink files in this repository were recovered from the uploaded Arduino workspace.

## Generated header folder

The generated headers were stored under:

```text
Arduino/libraries/New folder/mavlink/
```

The folder name was not `custom`, which explains why it was easy to overlook.

## Custom XML

The short custom definition was stored at:

```text
Arduino/New folder/minimal.xml
```

Its contents declare:

```text
HEARTBEAT
GLOBAL_POSITION_INT
```

## Historical sketch

The archived sketch:

```text
Arduino/sketch_nov1a/sketch_nov1a.ino
```

contains a commented include line explicitly describing the custom MAVLink library.

That historical sketch also contains several manual MAVLink parsing/checksum experiments.

It is preserved under:

```text
legacy/sketch_nov1a_original.ino
```

without rewriting it into the clean examples.
