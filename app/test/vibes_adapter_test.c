// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Herman Persitz

// Vibration priority in vibes_adapter.c. The fake models the SDK rule: a new
// vibe request is ignored while one is running, and vibes_cancel() stops the
// running one.
#include "vibes_adapter.h"

#include <stddef.h>

#include "pebble.h"  // test/fakes/pebble.h -- see test/Makefile's -I ordering
#include "testlog_am.h"
#include "unity.h"

// The first pulse length (ms) identifies which pattern is running; 0 is idle.
#define PLAYING_SHORT_PULSE 1
#define PLAYING_COUNTDOWN_ALARM 200
#define PLAYING_REPEAT_ALARM 250

static uint32_t s_playing;

void vibes_enqueue_custom_pattern(VibePattern pattern) {
  if (s_playing == 0) s_playing = pattern.durations[0];
}

void vibes_short_pulse(void) {
  if (s_playing == 0) s_playing = PLAYING_SHORT_PULSE;
}

void vibes_cancel(void) { s_playing = 0; }

void testlog(const char *tag, const char *data) {
  (void)tag;
  (void)data;
}

void setUp(void) { s_playing = 0; }
void tearDown(void) {}

void test_countdown_alarm_plays_over_a_running_reject(void) {
  vibes_adapter_reject();
  vibes_adapter_alarm(false);
  TEST_ASSERT_EQUAL_INT(PLAYING_COUNTDOWN_ALARM, s_playing);
}

void test_repeat_alarm_plays_over_a_running_reject(void) {
  vibes_adapter_reject();
  vibes_adapter_alarm(true);
  TEST_ASSERT_EQUAL_INT(PLAYING_REPEAT_ALARM, s_playing);
}

void test_alarm_plays_over_a_running_confirm(void) {
  vibes_adapter_confirm();
  vibes_adapter_alarm(false);
  TEST_ASSERT_EQUAL_INT(PLAYING_COUNTDOWN_ALARM, s_playing);
}

void test_reject_and_confirm_do_not_stop_a_running_alarm(void) {
  vibes_adapter_alarm(true);
  vibes_adapter_reject();
  vibes_adapter_confirm();
  TEST_ASSERT_EQUAL_INT(PLAYING_REPEAT_ALARM, s_playing);
}

int main(void) {
  UNITY_BEGIN();
  RUN_TEST(test_countdown_alarm_plays_over_a_running_reject);
  RUN_TEST(test_repeat_alarm_plays_over_a_running_reject);
  RUN_TEST(test_alarm_plays_over_a_running_confirm);
  RUN_TEST(test_reject_and_confirm_do_not_stop_a_running_alarm);
  return UNITY_END();
}
