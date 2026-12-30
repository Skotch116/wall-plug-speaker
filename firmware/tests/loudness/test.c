#include "loudness.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#define FS 44100
static float buf[352 * 2];
static double phase;
static float rnd(void) { return (float)rand() / (float)RAND_MAX * 2 - 1; }
/* kind 0: sine; 1: noise bursts; 2: full-scale square steps. Returns rms in dB, tracks the peak. */
static double run(int kind, double hz, float amp, int blocks, float *peak) {
  double sum = 0; long n = 0; *peak = 0;
  for (int b = 0; b < blocks; b++) {
    size_t f = 1 + (size_t)rand() % 352;
    for (size_t i = 0; i < f; i++) {
      phase += hz / FS;
      float v = kind == 0 ? sinf((float)(2 * M_PI * fmod(phase, 1))) : kind == 1 ? rnd() * (rand() % 50 == 0) : (fmod(phase, 1) < .5 ? 1 : -1);
      buf[i * 2] = v * amp; buf[i * 2 + 1] = kind == 1 ? rnd() * amp : v * amp;
    }
    loudness_process(buf, f, FS);
    for (size_t i = 0; i < f * 2; i++) {
      assert(isfinite(buf[i])); *peak = fmaxf(*peak, fabsf(buf[i]));
      if (b > blocks / 2) { sum += buf[i] * buf[i]; n++; }
    }
  }
  return 10 * log10(sum / n + 1e-30) - 20 * log10(32768);
}
int main(void) {
  float pk; int b, c;
  assert(!loudness_active());
  loudness_set(99, 5000); loudness_get(&b, &c); assert(b == 12 && c == 400);
  loudness_set(-3, 10); loudness_get(&b, &c); assert(b == 0 && c == 60);
  /* flat: only a delay of 64 frames */
  loudness_set(1, 0); loudness_set(0, 0); assert(!loudness_active());
  for (int i = 0; i < 352; i++) buf[i * 2] = buf[i * 2 + 1] = i == 10 ? 1000 : 0;
  loudness_process(buf, 352, FS); assert(fabsf(buf[74 * 2] - 1000) < .1f && buf[73 * 2] == 0 && buf[75 * 2] == 0);
  loudness_set(6, 140);
  double q = run(0, 1000, 3276.8f, 400, &pk); printf("quiet 1 kHz   %.2f dB (was -23.01)\n", q); assert(fabs(q + 17.01) < .1);
  q = run(0, 40, 3276.8f, 400, &pk);  printf("quiet 40 Hz   %.2f dB (was -23.01)\n", q); assert(q < -36);
  q = run(0, 1000, 32767, 600, &pk);  printf("full 1 kHz    %.2f dB, peak %.0f\n", q, pk); assert(pk <= 32001 && q > -3.4);
  for (int boost = 0; boost <= 12; boost += 3) for (int kind = 0; kind < 3; kind++) for (int cut = 0; cut <= 280; cut += 140) {
    loudness_set(boost, cut); run(kind, 37 + 313 * kind, 32767, 500, &pk);
    if (pk > 32010) { printf("boost %d kind %d cut %d peak %.1f\n", boost, kind, cut, pk); return 1; }
  }
  q = run(0, 1000, 0, 2000, &pk); assert(q < -200);
  puts("loudness: all checks passed"); return 0;
}
