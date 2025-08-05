#ifndef UART_H
#define UART_H

#include <stdint.h>

/* Открывает порт. Возвращает fd или -1 */
int uart_open(const char *device, uint32_t baud);

/* Закрывает порт */
void uart_close(int fd);

/* Отправляет один байт */
int uart_send(int fd, uint8_t byte);

#endif