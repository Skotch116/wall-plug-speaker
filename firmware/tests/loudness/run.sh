#!/bin/sh
# Checks the loudness boost on this computer.
cd "$(dirname "$0")" && cc -O1 -Wall -Wextra -Werror -fsanitize=address,undefined -I../../main/audio test.c ../../main/audio/loudness.c -lm -o "${TMPDIR:-/tmp}/loudness" && "${TMPDIR:-/tmp}/loudness"
