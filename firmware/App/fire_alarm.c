#include "fire_alarm.h"

void fire_alarm_init(FireAlarm *alarm)
{
  alarm->state = FIRE_STATE_NORMAL;
  alarm->confirm_count = 0;
}

int16_t fire_temp_c_from_adc(uint16_t temp_raw)
{
  /* LM35, 12 bit, 3.3 V: C = adc * 3300 / 4095 / 10 */
  return (int16_t)(((uint32_t)temp_raw * 3300u) / 4095u / 10u);
}

bool fire_sample_is_valid(const FireSample *sample)
{
  if (sample->smoke_raw < FIRE_SMOKE_VALID_MIN || sample->smoke_raw > FIRE_SMOKE_VALID_MAX) {
    return false;
  }
  if (sample->temp_raw < FIRE_TEMP_VALID_MIN || sample->temp_raw > FIRE_TEMP_VALID_MAX) {
    return false;
  }
  return true;
}

static void drive_outputs(FireStatus *status)
{
  status->alarm_led = status->state == FIRE_STATE_ALARM;
  status->buzzer = status->state == FIRE_STATE_ALARM;
  status->fault_led = status->state == FIRE_STATE_FAULT;
}

void fire_alarm_step(FireAlarm *alarm, const FireSample *sample, FireStatus *status)
{
  status->temp_c = fire_temp_c_from_adc(sample->temp_raw);

  if (!fire_sample_is_valid(sample)) {
    alarm->state = FIRE_STATE_FAULT;
    alarm->confirm_count = 0;
    status->state = alarm->state;
    status->confirm_count = 0;
    drive_outputs(status);
    return;
  }

  const bool over = sample->smoke_raw >= FIRE_SMOKE_ALARM_RAW || status->temp_c >= FIRE_TEMP_ALARM_C;
  if (over) {
    if (alarm->confirm_count < 255u) {
      alarm->confirm_count++;
    }
  } else {
    alarm->confirm_count = 0;
  }

  if (alarm->state == FIRE_STATE_ALARM) {
    /* Kosul suruyorsa buton alarmi dusurmez. Kosul yoksa buton mandali acar. */
    if (!over && sample->reset_pressed) {
      alarm->state = FIRE_STATE_NORMAL;
    }
  } else if (alarm->confirm_count >= FIRE_ALARM_CONFIRM_COUNT) {
    alarm->state = FIRE_STATE_ALARM;
  } else {
    alarm->state = FIRE_STATE_NORMAL;
  }

  status->state = alarm->state;
  status->confirm_count = alarm->confirm_count;
  drive_outputs(status);
}

const char *fire_state_name(FireState state)
{
  switch (state) {
  case FIRE_STATE_ALARM:
    return "ALARM";
  case FIRE_STATE_FAULT:
    return "FAULT";
  case FIRE_STATE_NORMAL:
  default:
    return "NORMAL";
  }
}
