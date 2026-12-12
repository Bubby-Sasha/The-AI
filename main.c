#include <linux/input-event-codes.h> // Input events (second argument)
#include <stdio.h>
#include <unistd.h>
#include <linux/input.h> // input struct header
#include <fcntl.h>
#include <sys/ioctl.h> // ioctl manager
#include <linux/uinput.h> // uinput commands (first argument)
#include "emit.c"
#include "emit.h"
#include "setup.c"

extern int fd;

int main(void)
{
    void emit(int fd, int type, int code, int val);
    int fd = setup_ioctl();
    // First event!!
    emit(fd, EV_ABS, ABS_X, 702);
    emit(fd, EV_ABS, ABS_Y, 330);
    emit(fd, EV_SYN, SYN_REPORT, 0);

    /*
    * Give userspace some time to read the events before we destroy the
    * device with UI_DEV_DESTOY. - Documenter
    */
    sleep(1);

    ioctl(fd, UI_DEV_DESTROY);
    close(fd);

    // Debug to tell if it ended or not (infinite loops were common before)
    printf("Goodbai!");
    return 0;
}