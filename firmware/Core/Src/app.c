#include "app.h"

#include <stdio.h>

void app_init(App *app, const AppIo *io)
{
  fire_alarm_init(&app->alarm);
  app->io = *io;
  app->sample_due = false;
  app->io.write_alarm_led(false);
  app->io.write_buzzer(false);
  app->io.write_fault_led(false);
}

void app_on_timer_tick(App *app)
{
  app->sample_due = true;
}

void app_poll(App *app)
{
  if (!app->sample_due) {
    return;
  }
  app->sample_due = false;

  FireSample sample;
  sample.smoke_raw = app->io.read_smoke_raw();
  sample.temp_raw = app->io.read_temp_raw();
  sample.reset_pressed = app->io.reset_pressed();

  FireStatus status;
  fire_alarm_step(&app->alarm, &sample, &status);

  app->io.write_alarm_led(status.alarm_led);
  app->io.write_buzzer(status.buzzer);
  app->io.write_fault_led(status.fault_led);

  char line[96];
  (void)snprintf(line, sizeof line, "SMOKE=%u TEMP=%dC STATE=%s CONFIRM=%u\r\n",
                 (unsigned)sample.smoke_raw, (int)status.temp_c, fire_state_name(status.state),
                 (unsigned)status.confirm_count);
  app->io.uart_send(line);
}
