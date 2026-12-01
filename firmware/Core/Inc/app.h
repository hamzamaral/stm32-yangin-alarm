#ifndef APP_H
#define APP_H

#include "fire_alarm.h"

/* Donanim bagimsiz cevre arayuzu. STM32 portu HAL cagirir, sim portu senaryo oynatir. */
typedef struct {
  uint16_t (*read_smoke_raw)(void);
  uint16_t (*read_temp_raw)(void);
  bool (*reset_pressed)(void);
  void (*write_alarm_led)(bool on);
  void (*write_buzzer)(bool on);
  void (*write_fault_led)(bool on);
  void (*uart_send)(const char *line);
} AppIo;

typedef struct {
  FireAlarm alarm;
  AppIo io;
  bool sample_due;
} App;

void app_init(App *app, const AppIo *io);
void app_on_timer_tick(App *app);
void app_poll(App *app);

#endif
