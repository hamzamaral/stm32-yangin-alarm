#ifndef FIRE_ALARM_H
#define FIRE_ALARM_H

#include <stdint.h>
#include <stdbool.h>

/* Aday tarafindan secilen esikler. 12 bit ADC, Vref = 3.3 V.
 * LM35: 10 mV/°C. 60 °C -> 600 mV -> ADC 745 (tamsayi bolme).
 * Duman: ham ADC. 2000 ve uzeri yogun duman kabul edilir.
 * 0'a yakin veya raya yakin okuma baglanti kopugu / gecersiz veridir. */
#define FIRE_ADC_FULL_SCALE      4095u
#define FIRE_SMOKE_ALARM_RAW     2000u
#define FIRE_TEMP_ALARM_C        60
#define FIRE_SMOKE_VALID_MIN     20u
#define FIRE_SMOKE_VALID_MAX     4080u
#define FIRE_TEMP_VALID_MIN      10u
#define FIRE_TEMP_VALID_MAX      1600u
#define FIRE_ALARM_CONFIRM_COUNT 3u

typedef enum {
  FIRE_STATE_NORMAL = 0,
  FIRE_STATE_ALARM,
  FIRE_STATE_FAULT
} FireState;

typedef struct {
  uint16_t smoke_raw;
  uint16_t temp_raw;
  bool reset_pressed;
} FireSample;

typedef struct {
  FireState state;
  uint8_t confirm_count;
  int16_t temp_c;
  bool alarm_led;
  bool buzzer;
  bool fault_led;
} FireStatus;

typedef struct {
  FireState state;
  uint8_t confirm_count;
} FireAlarm;

void fire_alarm_init(FireAlarm *alarm);
int16_t fire_temp_c_from_adc(uint16_t temp_raw);
bool fire_sample_is_valid(const FireSample *sample);
void fire_alarm_step(FireAlarm *alarm, const FireSample *sample, FireStatus *status);
const char *fire_state_name(FireState state);

#endif
