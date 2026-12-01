#include "app.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* Donanim yokken oynatilan olcumler. temp_raw 745 = 60 C. */
typedef struct {
  uint16_t smoke;
  uint16_t temp;
  bool reset;
  const char *note;
} ScriptStep;

static const ScriptStep kScript[] = {
    {400, 400, false, "oda sicakligi"},
    {2100, 400, false, "duman 1/3"},
    {1800, 400, false, "duman dustu, sayac sifir"},
    {2200, 400, false, "duman 1/3"},
    {2300, 400, false, "duman 2/3"},
    {2400, 400, false, "duman 3/3 alarm"},
    {2400, 400, true, "buton ama kosul suruyor"},
    {400, 400, false, "kosul bitti, mandal duruyor"},
    {400, 400, true, "buton alarmi sifirlar"},
    {0, 400, false, "duman hatti kopuk"},
    {400, 745, false, "60 C 1/3"},
    {400, 800, false, "sicak 2/3"},
    {400, 900, false, "sicak 3/3 alarm"},
};

static size_t g_index;
static char g_last_uart[128];
static bool g_led;
static bool g_buzzer;
static bool g_fault;

static uint16_t read_smoke(void) { return kScript[g_index].smoke; }
static uint16_t read_temp(void) { return kScript[g_index].temp; }
static bool read_reset(void) { return kScript[g_index].reset; }
static void write_alarm_led(bool on) { g_led = on; }
static void write_buzzer(bool on) { g_buzzer = on; }
static void write_fault_led(bool on) { g_fault = on; }
static void uart_send(const char *line)
{
  snprintf(g_last_uart, sizeof g_last_uart, "%s", line);
}

int main(void)
{
  App app;
  const AppIo io = {read_smoke, read_temp, read_reset, write_alarm_led, write_buzzer, write_fault_led, uart_send};
  app_init(&app, &io);

  const size_t count = sizeof kScript / sizeof kScript[0];
  for (g_index = 0; g_index < count; g_index++) {
    app_on_timer_tick(&app);
    app_poll(&app);
    printf("t=%02u %-28s LED=%d BUZZ=%d FAULT=%d %s", (unsigned)g_index, kScript[g_index].note, g_led,
           g_buzzer, g_fault, g_last_uart);
  }
  return 0;
}
