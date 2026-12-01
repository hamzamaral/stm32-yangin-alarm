# Yangın algılama ve alarm kontrolü

STM32F401 (Nucleo-F401RE) için yangın alarm yazılımı. Sensörler donanımda ADC ile okunur; donanım yokken aynı karar mantığı `sim` programında çalışır.

## Ne yapar

Her saniye bir örnek alınır. Duman ham ADC, sıcaklık LM35 varsayımıyla dereceye çevrilir. Eşik art arda üç örnekte aşılırsa sistem **ALARM** olur, LED ve buzzer açılır. Alarm, koşullar sürdüğü sürece butonla silinmez. Koşul kalktıktan sonra buton **NORMAL** durumuna döndürür. Kopuk hat veya raya yapışmış okuma hemen **FAULT** olur.

Eşikler `firmware/App/fire_alarm.h` içindedir: duman 2000, sıcaklık 60 °C, onay sayısı 3.

## Pinler

| İş | Pin |
| --- | --- |
| Duman ADC | PA0, ADC1_IN0 |
| Sıcaklık ADC (LM35) | PA1, ADC1_IN1 |
| Alarm LED | PA5 |
| Buzzer | PB0 |
| Hata LED | PA6 |
| Sıfırlama butonu | PC13, basılıyken 0 |
| UART | USART2, 115200 8N1, PA2/PA3 |

TIM2, 84 MHz zamanlayıcı saatinde prescaler 8399 ve period 9999 ile 1 Hz üretir. Kesme yalnızca örnek bayrağını kurar. ADC okuma, durum güncelleme ve UART ana döngüdedir.

UART satırı: `SMOKE=<ham> TEMP=<C>C STATE=<NORMAL|ALARM|FAULT> CONFIRM=<0-3>`

## STM32CubeIDE

1. Yeni STM32F401RE projesi açın, HAL sürücüsünü ekleyin.
2. Bu depodaki `firmware/App` ve `firmware/Core` dosyalarını projeye alın.
3. Cube’un ürettiği `main.c` yerine buradaki `firmware/Core/Src/main.c` kullanılsın. `stm32f4xx_hal.h` Cube paketinden gelir; bu depoda HAL kütüphanesinin tamamı yoktur.
4. TIM2 genel kesmesi açık olsun.

LL karşılığı: ADC tek dönüşüm `ADC_CR2_ADON` ve `ADC_CR2_SWSTART`, sonuç `ADC_DR`. TIM2 `PSC=8399`, `ARR=9999`, `DIER` güncelleme kesmesi. GPIO çıkışları `BSRR` ile set/reset.

## Bu bilgisayarda doğrulama

Donanım gerekmez.

```bash
make test
make sim
```

Windows'ta make yoksa `build-host.bat` aynı iki programı Visual Studio derleyicisiyle üretir.

`make test` üç ölçüm kuralını, sayaç sıfırlamayı, mandalı, sıcaklık eşiğini ve hata durumunu kontrol eder. `make sim` aynı akışın UART ve LED izini basar.
