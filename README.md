# wav2uart

Превращает моно 16-бит WAV в поток '0'/'1' по UART и управляет Arduino (LED + buzzer).

## Сборка

```bash
make            # bin/wav2uart
make test       # юнит-тесты
make flash      # залить скетч в Arduino
