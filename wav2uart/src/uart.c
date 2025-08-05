#include "uart.h"
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

int uart_open(const char *device, uint32_t baud) {
    int fd = open(device, O_WRONLY | O_NOCTTY | O_SYNC);
    if (fd < 0) return -1;

    struct termios tio;
    tcgetattr(fd, &tio);
    cfsetospeed(&tio, baud);
    cfsetispeed(&tio, baud);
    tio.c_cflag = (tio.c_cflag & ~CSIZE) | CS8;   /* 8N1 */
    tio.c_cflag &= ~(PARENB | CSTOPB | CRTSCTS);
    tio.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    tio.c_oflag &= ~OPOST;
    tcsetattr(fd, TCSANOW, &tio);
    return fd;
}

void uart_close(int fd) {
    close(fd);
}

int uart_send(int fd, uint8_t byte) {
    return write(fd, &byte, 1) == 1 ? 0 : -1;
}