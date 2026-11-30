#ifndef EB_SERIAL_PORT_H
#define EB_SERIAL_PORT_H
#include <termios.h>

/* Open an authorized tty as raw, nonblocking, 8N1, local, no flow control.
 * speed is a Bnnn constant (not a numeric baud rate). Caller closes fd.
 * This changes the tty's settings and does not restore them on close. */
int eb_serial_open(const char *path, speed_t speed);
#endif
