// SPDX-FileCopyrightText: 2026 airplay-esp32 contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "loudness.h"

#include <math.h>
#include <stdatomic.h>
#include <string.h>

#define N         LOUDNESS_LOOKAHEAD
#define CEILING   32000.0f /* -0.2 dB */
#define UNITY     (1 << 24)
#define RELEASE_S 0.15f

/* Boost and cut in one word, so the writer never sees half a change. */
static _Atomic uint32_t s_want;

/* Writer side. */
static uint32_t s_have = UINT32_MAX, s_rate;
static float s_drive, s_b0, s_b1, s_a1, s_a2, s_rel;
static float s_z1[2], s_z2[2];
static float s_delay[N][2];
/* The lowest gain asked for in the last N frames: a queue of rising gains. */
static float s_q_gain[N];
static uint32_t s_q_at[N], s_q_head, s_q_len, s_now;
static float s_env = 1.0f;
/* Its average over N frames, in whole numbers so the sum cannot drift. */
static int32_t s_avg[N], s_sum;
static bool s_started;

static int clamp(int v, int lo, int hi) {
  return v < lo ? lo : v > hi ? hi : v;
}

void loudness_set(int boost_db, int cut_hz) {
  boost_db = clamp(boost_db, 0, LOUDNESS_BOOST_MAX_DB);
  cut_hz =
      cut_hz <= 0 ? 0 : clamp(cut_hz, LOUDNESS_CUT_MIN_HZ, LOUDNESS_CUT_MAX_HZ);
  atomic_store(&s_want, (uint32_t)boost_db << 16 | (uint32_t)cut_hz);
}

void loudness_get(int *boost_db, int *cut_hz) {
  const uint32_t want = atomic_load(&s_want);
  *boost_db = (int)(want >> 16);
  *cut_hz = (int)(want & 0xffff);
}

bool loudness_active(void) {
  return atomic_load(&s_want) != 0;
}

static void design(uint32_t want, uint32_t rate) {
  s_have = want;
  s_rate = rate;
  s_drive = powf(10.0f, (float)(want >> 16) / 20.0f);
  s_rel = 1.0f - expf(-1.0f / (RELEASE_S * (float)rate));
  const float hz = (float)(want & 0xffff);
  if (hz == 0.0f) {
    s_b0 = 1.0f;
    s_b1 = s_a1 = s_a2 = 0.0f;
    memset(s_z1, 0, sizeof(s_z1));
    memset(s_z2, 0, sizeof(s_z2));
    return;
  }
  /* Second-order Butterworth high-pass; b2 equals b0. */
  const float w = 2.0f * (float)M_PI * hz / (float)rate;
  const float alpha = sinf(w) * (float)M_SQRT1_2;
  const float a0 = 1.0f + alpha;
  s_b0 = (1.0f + cosf(w)) * 0.5f / a0;
  s_b1 = -2.0f * s_b0;
  s_a1 = -2.0f * cosf(w) / a0;
  s_a2 = (1.0f - alpha) / a0;
}

static inline float highpass(int ch, float x) {
  const float y = s_b0 * x + s_z1[ch];
  s_z1[ch] = s_b1 * x - s_a1 * y + s_z2[ch];
  s_z2[ch] = (s_b1 == 0.0f ? 0.0f : s_b0) * x - s_a2 * y;
  return y;
}

/* Counts in the gain the frame entering the delay needs. Every gain averaged
 * is at or below what the frame about to leave needs, since that frame was in
 * the window of each, so it cannot pass the ceiling. */
static inline void limiter_push(float need) {
  if (s_q_len > 0 && s_now - s_q_at[s_q_head] >= N) {
    s_q_head = (s_q_head + 1) % N;
    s_q_len--;
  }
  while (s_q_len > 0 && s_q_gain[(s_q_head + s_q_len - 1) % N] >= need) {
    s_q_len--;
  }
  const uint32_t tail = (s_q_head + s_q_len) % N;
  s_q_gain[tail] = need;
  s_q_at[tail] = s_now;
  s_q_len++;

  const float low = s_q_gain[s_q_head];
  s_env = low < s_env ? low : s_env + (low - s_env) * s_rel;
  const uint32_t at = s_now % N;
  const int32_t q = (int32_t)(s_env * (float)UNITY);
  s_sum += q - s_avg[at];
  s_avg[at] = q;
}

void loudness_process(float *buf, size_t frames, uint32_t rate) {
  const uint32_t want = atomic_load(&s_want);
  if (want != s_have || rate != s_rate) {
    design(want, rate);
  }
  if (!s_started) {
    s_started = true;
    for (int i = 0; i < N; i++) {
      s_avg[i] = UNITY;
    }
    s_sum = UNITY * N;
  }
  for (size_t i = 0; i < frames * 2; i += 2) {
    const float l = highpass(0, buf[i]) * s_drive;
    const float r = highpass(1, buf[i + 1]) * s_drive;
    const float peak = fmaxf(fabsf(l), fabsf(r));
    float *slot = s_delay[s_now % N];
    const float out_l = slot[0], out_r = slot[1];
    slot[0] = l;
    slot[1] = r;
    /* The frame leaving now went in N frames ago, just outside the window
     * once this one is counted, so its gain is taken before that. */
    const float gain = (float)s_sum * (1.0f / ((float)UNITY * N));
    buf[i] = out_l * gain;
    buf[i + 1] = out_r * gain;
    limiter_push(peak > CEILING ? CEILING / peak : 1.0f);
    s_now++;
  }
  /* A fading tail must not linger as ever smaller numbers. */
  for (int ch = 0; ch < 2; ch++) {
    if (fabsf(s_z1[ch]) < 1e-6f && fabsf(s_z2[ch]) < 1e-6f) {
      s_z1[ch] = s_z2[ch] = 0.0f;
    }
  }
}
