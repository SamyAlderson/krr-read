# krr-read

[![CI](https://github.com/SamyAlderson/krr-read/actions/workflows/ci.yml/badge.svg)](https://github.com/SamyAlderson/krr-read/actions/workflows/ci.yml)

A small C99 tool that streams a file through a fixed-size ring buffer and
writes the bytes to standard output unchanged.

It exists to make the ring buffer observable: the same data goes in and comes
out, but it travels through a buffer that keeps wrapping when the input is
larger than the capacity. Nothing is translated, encoded or trimmed.

## Build

Requires a C99 compiler and `make`. No external libraries.

```sh
make
```

The binary lands in `bin/krr-read`.

## Usage

```sh
bin/krr-read FILE
bin/krr-read -s SIZE FILE
```

| Option | Meaning |
|--------|---------|
| `-s SIZE` | Ring buffer capacity in bytes. Default `1024` (see `config.h`). |
| `-h`, `--help` | Print usage and exit. |
| `--` | End of options; the next argument is the file path. |

Examples:

```sh
# Default capacity, output to stdout.
bin/krr-read tests/sample.txt

# Force wraparound: 7 bytes of ring for a larger file.
bin/krr-read -s 7 tests/sample.txt > copy.txt

# A one-byte ring is legal, if slow.
bin/krr-read -s 1 big.log > /dev/null
```

The output is byte-identical to the input, so `cmp` should be silent:

```sh
bin/krr-read -s 7 tests/sample.txt | cmp - tests/sample.txt
```

## Exit codes

| Code | Meaning |
|------|---------|
| `0` | Success. |
| `1` | Usage error, unreadable input, or a write failure on stdout. |
| `2` | Invalid `-s` value (zero, non-digit, overflow) or unknown option. |

## Layout

```
config.h              default ring capacity (KRR_RINGBUF_SIZE)
src/ringbuf.h         ring buffer struct, error codes, API
src/ringbuf.c         no-allocation ring implementation
src/utils.h/.c        diagnostics and size parsing
src/main.c            CLI: argument parsing, read/write pump
tests/test_ringbuf.c  unit checks (wrap, full, empty, NULL safety)
tests/test_cli.sh     end-to-end checks on the binary
tests/sample.txt      input used by the CLI checks
```

The ring buffer never allocates: `krr_ringbuf_init` receives caller-owned
storage and every accessor is NULL-safe. `main` allocates exactly `SIZE` bytes
once and frees them at exit.

## Tests

```sh
make test    # unit + CLI
make unit    # ring buffer checks only
make cli     # binary end-to-end checks only
make clean
```

## Limits

- Single-threaded, no concurrency.
- One input file per invocation; there is no glob or multi-file mode.
- Reads from a path only. `-` is not treated as standard input.
- Memory use is the ring capacity plus a fixed 512-byte I/O chunk.
- Intermediate bytes are not persisted anywhere: the ring is the only buffer,
  and it is drained as soon as it fills.

## License

MIT. See [LICENSE](LICENSE).
