#include "fire_alarm.h"

#include <stdio.h>
#include <stdlib.h>

static int g_failed;

static void expect_state(const char *name, FireState actual, FireState expected)
{
  if (actual != expected) {
    fprintf(stderr, "FAIL %s: got %s expected %s\n", name, fire_state_name(actual), fire_state_name(expected));
    g_failed++;
  }
}

static FireStatus step(FireAlarm *alarm, uint16_t smoke, uint16_t temp, bool reset)
{
  FireSample sample = {smoke, temp, reset};
  FireStatus status;
  fire_alarm_step(alarm, &sample, &status);
  return status;
}

static void test_three_samples_required(void)
{
  FireAlarm alarm;
  fire_alarm_init(&alarm);
  expect_state("1", step(&alarm, 2200, 400, false).state, FIRE_STATE_NORMAL);
  expect_state("2", step(&alarm, 2200, 400, false).state, FIRE_STATE_NORMAL);
  FireStatus third = step(&alarm, 2200, 400, false);
  expect_state("3", third.state, FIRE_STATE_ALARM);
  if (!third.alarm_led || !third.buzzer || third.fault_led) {
    fprintf(stderr, "FAIL alarm cikislari\n");
    g_failed++;
  }
}

static void test_gap_resets_count(void)
{
  FireAlarm alarm;
  fire_alarm_init(&alarm);
  step(&alarm, 2200, 400, false);
  step(&alarm, 2200, 400, false);
  expect_state("gap", step(&alarm, 100, 400, false).state, FIRE_STATE_NORMAL);
  step(&alarm, 2200, 400, false);
  expect_state("not yet", step(&alarm, 2200, 400, false).state, FIRE_STATE_NORMAL);
}

static void test_latch_and_button(void)
{
  FireAlarm alarm;
  fire_alarm_init(&alarm);
  step(&alarm, 2200, 400, false);
  step(&alarm, 2200, 400, false);
  step(&alarm, 2200, 400, false);
  expect_state("held", step(&alarm, 100, 400, false).state, FIRE_STATE_ALARM);
  expect_state("button while hot", step(&alarm, 2300, 400, true).state, FIRE_STATE_ALARM);
  expect_state("button when clear", step(&alarm, 100, 400, true).state, FIRE_STATE_NORMAL);
}

static void test_temperature_threshold(void)
{
  FireAlarm alarm;
  fire_alarm_init(&alarm);
  /* 745 ADC tamsayi bolmede 60 C eder. 744 bir derece asagida kalir. */
  step(&alarm, 400, 745, false);
  step(&alarm, 400, 745, false);
  expect_state("temp", step(&alarm, 400, 745, false).state, FIRE_STATE_ALARM);
}

static void test_fault(void)
{
  FireAlarm alarm;
  fire_alarm_init(&alarm);
  FireStatus open_wire = step(&alarm, 0, 400, false);
  expect_state("open", open_wire.state, FIRE_STATE_FAULT);
  if (open_wire.alarm_led || open_wire.buzzer || !open_wire.fault_led) {
    fprintf(stderr, "FAIL hata cikislari\n");
    g_failed++;
  }
  FireStatus rail = step(&alarm, 400, 4095, false);
  expect_state("rail", rail.state, FIRE_STATE_FAULT);
  expect_state("recovered", step(&alarm, 400, 400, false).state, FIRE_STATE_NORMAL);
}

static void test_temp_conversion(void)
{
  const int16_t at_60 = fire_temp_c_from_adc(745);
  if (at_60 < 59 || at_60 > 61) {
    fprintf(stderr, "FAIL sicaklik donusumu %d\n", (int)at_60);
    g_failed++;
  }
}

int main(void)
{
  test_three_samples_required();
  test_gap_resets_count();
  test_latch_and_button();
  test_temperature_threshold();
  test_fault();
  test_temp_conversion();
  if (g_failed) {
    fprintf(stderr, "%d test failed\n", g_failed);
    return 1;
  }
  printf("all fire alarm tests passed\n");
  return 0;
}
