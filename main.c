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
#include <stdlib.h>

extern int fd;

int main(void)
{
    int laptop = 0;
    // printf("input plz\n");
    // scanf("%d", &laptop);
    int fd = setup_ioctl();
    int x_position_offset = 0;
    int y_position_offset = 0;
    int x_cell = 0;
    int y_cell = 0;
    int x_position = 0;
    int y_position = 0;
    int reset_beginner = 0;
    int reset_y = 0;
    int terminal_x = 2700;
    int terminal_y = 830;
    x_position_offset = 702 + 12;
    y_position_offset = 330 + 12;
    x_cell = 0;
    y_cell = 0;
    x_position = x_position_offset + 24*x_cell - 24;
    y_position = y_position_offset + 24*y_cell - 24;
    reset_beginner = x_position_offset + 24*5 - 48;
    reset_y = y_position_offset - 24*4;
    int rng = random()%9;
    int clicks = 200;
    char continues[16];

    void emit(int fd, int type, int code, int val);
    // First event!!
    reset:
    clicks = 100;
    while(clicks--){
        x_cell = rng;
        rng = random()%9;
        printf("%d\n", x_cell);
        y_cell = rng;
        rng = random()%9;
        printf("%d\n", y_cell);
        x_position = x_position_offset + 24*x_cell - 24;
        y_position = y_position_offset + 24*y_cell - 24;
        emit(fd, EV_ABS, ABS_X, x_position);
        emit(fd, EV_ABS, ABS_Y, y_position);
        emit(fd, EV_SYN, SYN_REPORT, 0);
        emit(fd, EV_KEY, BTN_LEFT, 1);
        emit(fd, EV_SYN, SYN_REPORT, 0);
        emit(fd, EV_KEY, BTN_LEFT, 0);
        emit(fd, EV_SYN, SYN_REPORT, 0);
        usleep(10);
    }
    emit(fd, EV_ABS, ABS_X, terminal_x);
    emit(fd, EV_ABS, ABS_Y, terminal_y);
    emit(fd, EV_SYN, SYN_REPORT, 0);
    emit(fd, EV_KEY, BTN_LEFT, 1);
    emit(fd, EV_SYN, SYN_REPORT, 0);
    emit(fd, EV_KEY, BTN_LEFT, 0);
    emit(fd, EV_SYN, SYN_REPORT, 0);
    printf("Continue?\n");
    fgets(continues, sizeof continues, stdin);
    if (continues[0] == '2' || continues[0] == '\n'){
        goto reset;
    }

    else if(continues[0] == '1'){
    emit(fd, EV_ABS, ABS_X, reset_beginner);
    emit(fd, EV_ABS, ABS_Y, reset_y);
    emit(fd, EV_SYN, SYN_REPORT, 0);
    emit(fd, EV_KEY, BTN_LEFT, 1);
    emit(fd, EV_SYN, SYN_REPORT, 0);
    emit(fd, EV_KEY, BTN_LEFT, 0);
    emit(fd, EV_SYN, SYN_REPORT, 0);
    usleep(100000);
    goto reset;
    }
    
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