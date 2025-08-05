#include "../include/uart.h"
#include <stdio.h>
#include <unistd.h>

int main() {
    int fd = uart_open("/dev/ttyUSB0", 115200);
    if (fd < 0) { perror("uart"); return 1; }
    uart_send(fd, 'A');
    uart_close(fd);
    return 0;
}