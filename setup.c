#include <linux/input-event-codes.h> // Input events (second argument)
#include <unistd.h>
#include <linux/input.h> // input struct header
#include <fcntl.h>
#include <sys/ioctl.h> // ioctl manager
#include <linux/uinput.h> // uinput commands (first argument)
#include <string.h>
extern int laptop;

static inline int setup_ioctl(void){
    struct uinput_setup usetup;
    // Inserting the device screen limits
    struct uinput_abs_setup x_setup = {0};
    x_setup.code = ABS_X;
    x_setup.absinfo.minimum = 1;
    x_setup.absinfo.maximum = 3456;

    struct uinput_abs_setup y_setup = {0};
    y_setup.code = ABS_Y;
    y_setup.absinfo.minimum = 1;

    y_setup.absinfo.maximum = 1080;

    // Opening the file
    int fd = open("/dev/uinput", O_WRONLY | O_NONBLOCK);
    // fd = file descriptor btw and uinput is where the linux gets hardware signals from, to make the virtual mouse

    ioctl(fd, UI_SET_EVBIT, EV_KEY);
    ioctl(fd, UI_SET_KEYBIT, BTN_LEFT);

    ioctl(fd, UI_ABS_SETUP, &x_setup);
    ioctl(fd, UI_ABS_SETUP, &y_setup);

    ioctl(fd, UI_SET_EVBIT, EV_ABS);
    ioctl(fd, UI_SET_ABSBIT, ABS_X);
    ioctl(fd, UI_SET_ABSBIT, ABS_Y);

    memset(&usetup, 0, sizeof(usetup));
    usetup.id.bustype = BUS_USB;
    usetup.id.vendor = 0x1234; /* sample vendor - Documenter*/
    usetup.id.product = 0x5678; /* sample product - Documenter */
    strcpy(usetup.name, "The AI.");

    ioctl(fd, UI_DEV_SETUP, &usetup);
    ioctl(fd, UI_DEV_CREATE);

    /*
    * On UI_DEV_CREATE the kernel will create the device node for this
    * device. We are inserting a pause here so that userspace has time
    * to detect, initialize the new device, and can start listening to
    * the event, otherwise it will not notice the event we are about
    * to send. This pause is only needed in our example code! - Documenter
    */
    sleep(1);
return fd;
}
