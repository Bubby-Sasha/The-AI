#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <unistd.h>
#include "stb_image.h"

int main(void){
    sleep(3);
    system("spectacle -b -n -m -o /tmp/shot.png");
    int width;
    int height;
    int channel;
    int x = 786;
    int y = 259;
    unsigned char *image = stbi_load("/tmp/shot.png", &width, &height, &channel, 0);
    if(image == NULL){
        printf("%s", stbi_failure_reason());
        return 1;
    }
    if (x<0 || x>=width || y<0 || y>=height){
        fprintf(stderr, "OOB\n");
        stbi_image_free(image);
        return 1;
    }
    int index = (y*width+x)*channel;
    int red = image[index];
    int green = image[index+1];
    int blue = image[index+2];
    printf("R: %d G: %d B: %d\n", red, green, blue);
    struct color { int Red; int Green; int Blue; } RGB;
    RGB.Red = red;
    RGB.Green = green;
    RGB.Blue = blue;
    printf("Red: %d Green: %d Blue %d", RGB.Red, RGB.Green, RGB.Blue);
    stbi_image_free(image);
    return 0;
}