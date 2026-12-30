// SPDX-FileCopyrightText: 2026 airplay-esp32 contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <stdbool.h>

// Undoes a bad update by itself. The first time a new firmware runs it is on
// trial: it has to get on the network and answer on its own web server, which
// is where the next update comes in. One that crashes, hangs or can't be
// reached is dropped for the firmware that ran before it. Call as early as
// possible in app_main; does nothing when the firmware isn't on trial.
void update_guard_start(void);

// Whether the running firmware is still on trial.
bool update_guard_on_trial(void);
