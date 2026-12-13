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
#include "stb_image.h"

extern int fd;

int main(void)
{
    int fd = setup_ioctl();

    int position_offset_x = 702 + 12;
    int position_offset_y = 330 + 12;
    int cell_x = 0;
    int cell_y = 0;
    int position_x = position_offset_x + 24*cell_x - 24;
    int position_y = position_offset_y + 24*cell_y - 24;

    int reset_beginner = position_offset_x + 24*5 - 48;
    int reset_y = position_offset_y - 24*4;

    int width;
    int height;
    int channel;
    int image_fail_y = 265;
    int image_succeed_y = 259;
    int image_x = 786;
    int image_y = image_fail_y;
    int black = 0;
    int default_r = 212;
    int default_g = 194;
    int default_b = 24;
    int win_r = 46;
    int win_g = 46;
    int win_b = 6;
    int wrong = 0;

    int rng = random()%9;
    int clicks = 200;
    char continues[16];
    int loops = 0;

    void emit(int fd, int type, int code, int val);
    // First event!!
    reset:
    clicks = 100;
    loop:
    while(clicks--){
        loops += 1;
        cell_x = rng;
        rng = random()%9;
        printf("%d\n", cell_x);
        cell_y = rng;
        rng = random()%9;
        printf("%d\n", cell_y);
        position_x = position_offset_x + 24*cell_x - 24;
        position_y = position_offset_y + 24*cell_y - 24;
        emit(fd, EV_ABS, ABS_X, position_x);
        emit(fd, EV_ABS, ABS_Y, position_y);
        emit(fd, EV_SYN, SYN_REPORT, 0);
        emit(fd, EV_KEY, BTN_LEFT, 1);
        emit(fd, EV_SYN, SYN_REPORT, 0);
        emit(fd, EV_KEY, BTN_LEFT, 0);
        emit(fd, EV_SYN, SYN_REPORT, 0);
        usleep(100);
        emit(fd, EV_ABS, ABS_X, 0);
        emit(fd, EV_ABS, ABS_Y, 0);
        emit(fd, EV_SYN, SYN_REPORT, 0);
        wrong = 0;
        if (loops%10 == 0){
            wronged:
            system("spectacle -b -n -m -o /tmp/shot.png");
            unsigned char *image = stbi_load("/tmp/shot.png", &width, &height, &channel, 0);
            if(image == NULL){
                printf("%s", stbi_failure_reason());
                break;
            }
            if (image_x<0 || image_x>=width || image_y<0 || image_y>=height){
                fprintf(stderr, "OOB\n");
                stbi_image_free(image);
            break;
            }
            int index = (image_y*width+image_x)*channel;
            int red = image[index];
            int green = image[index+1];
            int blue = image[index+2];
            struct color { int Red; int Green; int Blue; } RGB;
            RGB.Red = red;
            RGB.Green = green;
            RGB.Blue = blue;
            if (RGB.Red == black && RGB.Green == black && RGB.Blue == black) {
                emit(fd, EV_ABS, ABS_X, reset_beginner);
                emit(fd, EV_ABS, ABS_Y, reset_y);
                emit(fd, EV_SYN, SYN_REPORT, 0);
                usleep(1000);
                emit(fd, EV_KEY, BTN_LEFT, 1);
                emit(fd, EV_SYN, SYN_REPORT, 0);
                emit(fd, EV_KEY, BTN_LEFT, 0);
                emit(fd, EV_SYN, SYN_REPORT, 0);
                stbi_image_free(image);
                usleep(100000);
                goto reset;
            }
            else if (RGB.Red == default_r && RGB.Green == default_g && RGB.Blue == default_b) {
                goto loop;
            }
            else if (!(RGB.Red == default_r && RGB.Green == default_g && RGB.Blue == default_b) && !(RGB.Red == black && RGB.Green == black && RGB.Blue == black)) {
                printf("Wrong color bitch\n");
                printf("Red: %d Green: %d Blue %d\n", RGB.Red, RGB.Green, RGB.Blue);
                wrong += 1;
                if (wrong == 20){
                    stbi_image_free(image);
                    printf("Beyond saving\n");
                    break;
                }
                else{
                    stbi_image_free(image);
                    goto wronged;
                }
            }
            else{
                stbi_image_free(image);
                emit(fd, EV_ABS, ABS_X, 0);
                emit(fd, EV_ABS, ABS_Y, 0);
                emit(fd, EV_SYN, SYN_REPORT, 0);
                system("spectacle -b -n -m -o /tmp/shot.png");
                image_x = image_x;
                image_y = image_succeed_y;
                unsigned char *image = stbi_load("/tmp/shot.png", &width, &height, &channel, 0);
                if(image == NULL){
                    printf("%s", stbi_failure_reason());
                    break;
                }
                if (image_x<0 || image_x>=width || image_y<0 || image_y>=height){
                    fprintf(stderr, "OOB\n");
                    stbi_image_free(image);
                    break;
                }
                index = (image_y*width+image_x)*channel;
                red = image[index];
                green = image[index+1];
                blue = image[index+2];
                RGB.Red = red;
                RGB.Green = green;
                RGB.Blue = blue;
                if(RGB.Red == win_r && RGB.Green == win_g && RGB.Blue == win_b){
                    printf("WE DID IT!!!\n");
                    printf("Red: %d Green: %d Blue %d\n", RGB.Red, RGB.Green, RGB.Blue);
                    stbi_image_free(image);
                    break;
                }
                else{
                    printf("what the fuck happened\n");
                    printf("Red: %d Green: %d Blue %d\n", RGB.Red, RGB.Green, RGB.Blue);
                    break;
                }
                
            }
        }
        else{
            goto loop;
        }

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