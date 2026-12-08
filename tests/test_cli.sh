#!/bin/sh
set -eu

here=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
root=$(CDPATH= cd -- "$here/.." && pwd)
bin="$root/bin/krr-read"
sample="$here/sample.txt"

out=$(mktemp)
plain=$(mktemp)
trap 'rm -f "$out" "$plain"' EXIT HUP INT TERM

fail() {
    echo "FAIL: $1" >&2
    exit 1
}

[ -x "$bin" ] || fail "missing binary $bin"

# Straight passthrough.
"$bin" "$sample" > "$out"
cmp -s "$sample" "$out" || fail "passthrough mismatch"

# Ring smaller than the file forces wraparound mid-stream.
"$bin" -s 7 "$sample" > "$out"
cmp -s "$sample" "$out" || fail "wrapped passthrough mismatch"

# A one-byte capacity ring must still preserve order.
"$bin" -s 1 "$sample" > "$out"
cmp -s "$sample" "$out" || fail "single byte capacity mismatch"

# No trailing newline is invented (printf, not echo).
printf 'no trailing newline' > "$plain"
"$bin" -s 3 "$plain" > "$out"
cmp -s "$plain" "$out" || fail "trailing byte altered"

# Missing argument: usage error, exit 1.
set +e
"$bin" > /dev/null 2>&1
status=$?
set -e
[ "$status" -eq 1 ] || fail "missing file should exit 1, got $status"

# Invalid size: exit 2.
set +e
"$bin" -s 0 "$sample" > /dev/null 2>&1
status=$?
set -e
[ "$status" -eq 2 ] || fail "-s 0 should exit 2, got $status"

set +e
"$bin" -s nope "$sample" > /dev/null 2>&1
status=$?
set -e
[ "$status" -eq 2 ] || fail "-s nope should exit 2, got $status"

# Unknown option: exit 2.
set +e
"$bin" --wat "$sample" > /dev/null 2>&1
status=$?
set -e
[ "$status" -eq 2 ] || fail "unknown option should exit 2, got $status"

# Unreadable input: exit 1.
set +e
"$bin" /nonexistent > /dev/null 2>&1
status=$?
set -e
[ "$status" -eq 1 ] || fail "nonexistent file should exit 1, got $status"

# Help exits 0.
"$bin" -h > /dev/null
echo "cli: all checks passed"
