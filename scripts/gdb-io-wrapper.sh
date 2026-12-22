#!/usr/bin/env bash
set -euo pipefail

: "${CP_IO_INPUT:?CP_IO_INPUT is not set}"
: "${CP_IO_OUTPUT:?CP_IO_OUTPUT is not set}"

exec "$@" < "$CP_IO_INPUT" > "$CP_IO_OUTPUT"
