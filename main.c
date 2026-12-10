#include <linux/input-event-codes.h> // Input events (second argument)
#include <stdio.h>
#include <unistd.h>
#include <linux/input.h> // input struct header
#include <fcntl.h>
#include <sys/ioctl.h> // ioctl manager
#include <linux/uinput.h> // uinput commands (first argument)
#include <string.h>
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
    struct uinput_setup device_setup = {0};
    strncpy(device_setup.name, "The AI",
        80);
    device_setup.id.bustype = BUS_USB;
    device_setup.id.vendor =  1337;
    device_setup.id.product = 1;
    device_setup.id.version = 1;

    // set where to open the file
    int file_descriptor = open("/dev/uinput", O_WRONLY | O_NONBLOCK);
    
    // error check lol
    if (file_descriptor == -1){
        perror("open");
        return 1;
    }

    // 50 updates later... yeah just saying everything the device is capable of doing
    ioctl(file_descriptor, UI_SET_EVBIT, EV_KEY);
    ioctl(file_descriptor, UI_SET_EVBIT, EV_ABS);
    ioctl(file_descriptor, UI_SET_KEYBIT, BTN_LEFT);
    ioctl(file_descriptor, UI_SET_ABSBIT, ABS_X);
    ioctl(file_descriptor, UI_SET_ABSBIT, ABS_Y);
    ioctl(file_descriptor, UI_ABS_SETUP, &x_setup);
    ioctl(file_descriptor, UI_ABS_SETUP, &y_setup);
    ioctl(file_descriptor, UI_DEV_SETUP, &device_setup);

    // create the device with all previously stated settings
    ioctl(file_descriptor, UI_DEV_CREATE);

    // error check that gets tripped when running, no matter which part of the updates I put it always errors
    if (ioctl(file_descriptor, UI_SET_EVBIT, EV_KEY) == -1){
        perror("Documentation");
        return 1;
    }
    
    // making an event that moves to pixel 600, 600
    struct input_event event = {0};
    event.type = EV_ABS;
    event.code = ABS_X;
    event.value = 600;
    write(file_descriptor, &event, sizeof(event));
    event.type = EV_ABS;
    event.code = ABS_Y;
    event.value = 600;

    // synchronizing changes to effectuate them (idfk if I spelled effectuate right but whatever)
    write(file_descriptor, &event, sizeof(event));
    event.type = EV_SYN;
    event.code = SYN_REPORT;
    event.value = 0;
    write(file_descriptor, &event, sizeof(event));

    printf("goodbye");
    // aka "get fucked"
    return 0;
}