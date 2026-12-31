# What is different from airplay-esp32

This is [airplay-esp32](https://github.com/rbouteiller/airplay-esp32) at commit `35be6fc` (v0.3.0), changed by Steven Koch in December 2026. Same license: GPL-3.0-or-later with the additional permission in `LICENSE-EXCEPTION`.

- **Update safety:** a new version that doesn't start is undone (`main/network/update_guard.c`), and an interrupted Wi-Fi update no longer hangs the speaker (`ota.c`, `log_stream.c`).
- **HomePod joining:** a speaker that is already playing keeps playing when a HomePod joins and the clock jumps (`ptp_clock.c`).
- **Loudness:** an optional boost with a limiter for small speakers (`main/audio/loudness.c`).
- **Tuning page:** the software equalizer is on by default for the ESP32-S3 build.
- **System info** also shows the board, the software number and whether an update is on trial.
- **License list:** cJSON and the W5500 driver were added to `THIRD-PARTY-NOTICES.md`.
- The project's GitHub Actions files are left out.
