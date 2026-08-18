# Generation Notes

The exact historical command used to create the generated headers was not stored in the Arduino archive.

The generated files identify their source as:

```text
minimal.xml
```

and report MAVLink wire protocol:

```text
2.0
```

## Important XML dependency

The custom XML contains:

```xml
<include>common.xml</include>
```

Therefore a regeneration environment must be able to resolve `common.xml`.

A practical workflow is:

1. Obtain a MAVLink / pymavlink generation environment.
2. Place the custom `minimal.xml` beside the appropriate `common.xml`, or otherwise configure the generator's message-definition search path.
3. Generate C headers for MAVLink 2.0.
4. Compare the generated message set with the preserved output.

A typical modern pymavlink generator command has this shape:

```text
python -m pymavlink.tools.mavgen \
  --lang=C \
  --wire-protocol=2.0 \
  --output=<output-directory> \
  <path-to-minimal.xml>
```

The command above documents the intended workflow; it is not claimed to be the exact command originally used.

## Preserved output

Regeneration is not required to use this repository.

The complete generated header set recovered from the project is already included under:

```text
src/mavlink/
```
