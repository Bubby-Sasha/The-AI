#include <linux/input-event-codes.h> // Input events (second argument)
#include <stdio.h>
#include <unistd.h>
#include <linux/input.h> // input struct header
#include <fcntl.h>
#include <sys/ioctl.h> // ioctl manager
#include <linux/uinput.h> // uinput commands (first argument)
#include <string.h>
void emit(int fd, int type, int code, int val)
{
   struct input_event ie;

   ie.type = type;
   ie.code = code;
   ie.value = val;
   /* timestamp values below are ignored */
   ie.time.tv_sec = 0;
   ie.time.tv_usec = 0;

   write(fd, &ie, sizeof(ie));
}
int main(void) {
    int x = 600;
    int y = 600;
    // set x dimension of monitor
    struct uinput_abs_setup x_setup = {0};
    x_setup.code = ABS_X;
    x_setup.absinfo.minimum = 0;
    x_setup.absinfo.maximum = 1919;
    
    // set y dimension of monitor
    struct uinput_abs_setup y_setup = {0};
    y_setup.code = ABS_Y;
    y_setup.absinfo.minimum = 0;
    y_setup.absinfo.maximum = 1079;
    
    // set mandatory device info
    struct uinput_setup usetup;
    memset(&usetup, 0, sizeof(usetup));
    usetup.id.bustype = BUS_USB;
    usetup.id.vendor = 0x1234; /* sample vendor */
    usetup.id.product = 0x5678; /* sample product */
    strcpy(usetup.name, "The AI");

    // set where to open the file
    int fd = open("/dev/uinput", O_WRONLY | O_NONBLOCK);

    // insert repo code here
    int i = 50;

    // setup shit
    ioctl(fd, UI_SET_EVBIT, EV_KEY);
    ioctl(fd, UI_SET_KEYBIT, BTN_LEFT);

    ioctl(fd, UI_ABS_SETUP, &x_setup);
    ioctl(fd, UI_ABS_SETUP, &y_setup);

    ioctl(fd, UI_SET_EVBIT, EV_ABS);
    ioctl(fd, UI_SET_ABSBIT, ABS_X);
    ioctl(fd, UI_SET_ABSBIT, ABS_Y);

    ioctl(fd, UI_DEV_SETUP, &usetup);
    ioctl(fd, UI_DEV_CREATE);
    
    // executed shit
    while (i--) {
        emit(fd, EV_ABS, ABS_X, 200);
        emit(fd, EV_ABS, ABS_Y, 200);
        emit(fd, EV_SYN, SYN_REPORT, 0);
        usleep(15000);
   }

    printf("goodbye");
    // aka "get fucked"
    return 0;
}