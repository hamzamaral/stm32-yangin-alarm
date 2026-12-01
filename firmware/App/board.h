#ifndef BOARD_H
#define BOARD_H

/* Nucleo-F401RE pin haritasi.
 * TIM2 guncelleme kesmesi 1 Hz bayrak birakir; ADC ve UART ana dongude calisir. */

#define BOARD_SMOKE_ADC_CHANNEL   0u   /* PA0, ADC1_IN0 */
#define BOARD_TEMP_ADC_CHANNEL    1u   /* PA1, ADC1_IN1 */
#define BOARD_ALARM_LED_PORT_NAME "GPIOA"
#define BOARD_ALARM_LED_PIN       5u   /* PA5, karttaki yesil LED */
#define BOARD_BUZZER_PIN          0u   /* PB0 */
#define BOARD_FAULT_LED_PIN       6u   /* PA6 */
#define BOARD_RESET_BUTTON_PIN    13u  /* PC13, Nucleo mavi buton, basili = 0 */
#define BOARD_UART_BAUD           115200u

/* 84 MHz timer clock: 84e6 / 8400 / 10000 = 1 Hz */
#define BOARD_TIM2_PRESCALER      8399u
#define BOARD_TIM2_PERIOD         9999u

#endif
