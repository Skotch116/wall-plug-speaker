// SPDX-FileCopyrightText: 2026 airplay-esp32 contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "update_guard.h"

#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "ethernet.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lwip/sockets.h"
#include "wifi.h"

#include <string.h>
#include <unistd.h>

static const char *TAG = "update_guard";

#define CHECK_MS      5000
#define GOOD_CHECKS   6                  // in a row: half a minute of working
#define DEADLINE_US   (180 * 1000000LL)  // 3 minutes to get there

// Whether the web server answers a real request, asked over loopback.
static bool web_server_answers(void) {
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) {
    return false;
  }
  struct timeval wait = {.tv_sec = 3};
  setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &wait, sizeof(wait));
  setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &wait, sizeof(wait));
  struct sockaddr_in addr = {.sin_family = AF_INET,
                             .sin_port = htons(80),
                             .sin_addr.s_addr = htonl(INADDR_LOOPBACK)};
  static const char ask[] = "GET /api/status HTTP/1.1\r\nHost: localhost\r\n"
                            "Connection: close\r\n\r\n";
  static const char ok[] = "HTTP/1.1 200";
  char answer[sizeof(ok)] = {0};
  bool good =
      connect(fd, (struct sockaddr *)&addr, sizeof(addr)) == 0 &&
      send(fd, ask, sizeof(ask) - 1, 0) == (ssize_t)(sizeof(ask) - 1) &&
      recv(fd, answer, sizeof(ok) - 1, MSG_WAITALL) ==
          (ssize_t)(sizeof(ok) - 1) &&
      memcmp(answer, ok, sizeof(ok) - 1) == 0;
  close(fd);
  return good;
}

static void guard_task(void *arg) {
  (void)arg;
  int good = 0;
  while (esp_timer_get_time() < DEADLINE_US) {
    vTaskDelay(pdMS_TO_TICKS(CHECK_MS));
    bool up = wifi_is_connected() || ethernet_is_connected();
    good = up && web_server_answers() ? good + 1 : 0;
    if (good >= GOOD_CHECKS) {
      esp_err_t err = esp_ota_mark_app_valid_cancel_rollback();
      ESP_LOGI(TAG, "Update works, keeping it (%s)", esp_err_to_name(err));
      vTaskDelete(NULL);
    }
  }
  // Still on trial, so the bootloader goes back to the one before.
  ESP_LOGE(TAG, "Update can't be reached, going back to the one before");
  esp_restart();
}

bool update_guard_on_trial(void) {
  esp_ota_img_states_t state;
  return esp_ota_get_state_partition(esp_ota_get_running_partition(),
                                     &state) == ESP_OK &&
         state == ESP_OTA_IMG_PENDING_VERIFY;
}

void update_guard_start(void) {
  if (!update_guard_on_trial()) {
    return;
  }
  ESP_LOGW(TAG, "New firmware on trial");
  // Internal stack: it writes to flash. High priority, so a busy loop
  // elsewhere can't keep it from giving up.
  if (xTaskCreate(guard_task, "update_guard", 4096, NULL, 15, NULL) !=
      pdPASS) {
    ESP_LOGE(TAG, "No memory for the update guard");
    esp_restart();
  }
}
