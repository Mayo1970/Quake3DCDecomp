/* The crash screen's entry points, see port/crash.c. */
#ifndef PORT_CRASH_H
#define PORT_CRASH_H

void port_fatal(const char *message) __attribute__((noreturn));
void port_note_error(const char *message);
void port_watch_start(void);

#endif
