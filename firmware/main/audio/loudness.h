// SPDX-FileCopyrightText: 2026 airplay-esp32 contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

/**
 * More loudness from a small amplifier and driver (CONFIG_LOUDNESS): takes
 * out the bass the driver cannot play, turns the rest up, and holds the peaks
 * under full scale with a look-ahead limiter instead of letting them clip.
 * Runs after the volume, so the limiter only works when the speaker is loud.
 */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define LOUDNESS_BOOST_MAX_DB 12
#define LOUDNESS_CUT_MIN_HZ   60 /* 0 turns the bass cut off */
#define LOUDNESS_CUT_MAX_HZ   400
#define LOUDNESS_LOOKAHEAD    64 /* frames the audio is held back */

/** Any task. Values are brought into range. Applies to the next block. */
void loudness_set(int boost_db, int cut_hz);
void loudness_get(int *boost_db, int *cut_hz);
/** False with no boost and no cut: the output stage then skips this. */
bool loudness_active(void);
/** Writer task only: interleaved stereo in place, on the int16 scale. What
 * comes out never passes full scale. */
void loudness_process(float *buf, size_t frames, uint32_t rate);
