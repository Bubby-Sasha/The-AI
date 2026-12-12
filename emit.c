#include <linux/input-event-codes.h> // Input events (second argument)
#include <unistd.h>
#include <linux/input.h> // input struct header
#include <fcntl.h>
#include <sys/ioctl.h> // ioctl manager
#include <linux/uinput.h> // uinput commands (first argument)

#ifndef setup

#define setup

static inline void emit(int fd, int type, int code, int val)
{
    struct input_event ie;

    ie.type = type;
    ie.code = code;
    ie.value = val;
    /* timestamp values below are ignored - Documenter */
    ie.time.tv_sec = 0;
    ie.time.tv_usec = 0;

    write(fd, &ie, sizeof(ie));
}
#endif