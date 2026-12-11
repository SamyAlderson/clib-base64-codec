# clib-base64-codec

A strict base64 encoder and decoder written without the standard library, including the URL-safe alphabet and canonical validation.

A tool written in C11 — no third-party dependencies, no build magic, just the code and the tests that prove it behaves.

## Highlights

- Standard and URL-safe alphabets
- Strict padding and canonical-bit validation
- Round-trips every byte value

Domain: tool. Keywords: `encoding`, `base64`, `rfc4648`.

## Layout

```text
.
├── include/
│   └── base64_codec.h
├── src/
│   └── base64_codec.c
├── tests/
│   └── test_base64_codec.c
├── Makefile
├── CHANGELOG.md
└── .github/workflows/ci.yml
```

## Quick start

```c
#include "base64_codec.h"

char encoded[64];
base64_encode((const unsigned char *)"hello", 5, encoded, sizeof(encoded));

unsigned char decoded[64];
int length = base64_decode(encoded, strlen(encoded), decoded, sizeof(decoded));
```

## API

| Symbol | Description |
| --- | --- |
| `base64_encoded_size(length)` | Bytes needed for the encoded string plus NUL. |
| `base64_decoded_size(source, length)` | Bytes produced, or (size_t)-1 if invalid. |
| `base64_encode(source, length, target, size)` | Write a NUL-terminated string; -1 on error. |
| `base64_decode(source, length, target, size)` | Decode into bytes; -1 on error. |

## Tests

```bash
make test
```

The suite is plain `unittest` for Python and a self-contained assert harness for C. Both run with zero external services, which keeps the build reproducible on a Raspberry Pi.

## Design notes

Decoding rejects non-canonical input (for example 'Zh==' whose pad bits are not zero). Whitespace is not silently stripped.

## License

MIT — see [LICENSE](LICENSE). Copyright (c) 2026 Samy Alderson.
