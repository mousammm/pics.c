/*
 * Color is unsigned int 0xAABBGGRR
 */

#ifndef PICS_HEADER
#define PICS_HEADER

#include <stdio.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

typedef unsigned int u32;
typedef unsigned char u8;

void pics_fill(u32 *pixels, const int width, const int height, u32 color)
{
    for (size_t i = 0; i < width*height; ++i) {
        pixels[i] = color;
    }
}

void pics_save_to_ppm(u32 *pixels, const int width, const int height, const char *file_name)
{
    FILE *f = fopen(file_name, "wb");
    fprintf(f, "P6\n%d %d\n255\n", width, height);
    for (int i = 0; i < width*height; ++i) {
        u32 pixel = pixels[i]; // 0xAABBGGRR
        u8 bytes[3] = {
            (pixel >> (0*0)) & 0xFF, // RR
            (pixel >> (8*1)) & 0xFF, // GG
            (pixel >> (8*2)) & 0xFF, // BB
        };
        fwrite(bytes, sizeof(bytes), sizeof(u8), f);
    }

    fclose(f);
}

void pics_save_to_png(u32 *pixels, const int width, const int height, const char *file_name)
{
#ifndef STB_IMAGE_WRITE_IMPLEMENTATION
    fprintf(stderr, "ERR: #define STB_IMAGE_WRITE_IMPLEMENTATION\n");
    return;
#endif
    int channel = 4; // RGBA
    int stride_in_bytes = width * channel;
    int res = stbi_write_png(file_name, width, height, channel, pixels, stride_in_bytes);
    if (!res) {
        fprintf(stderr, "ERR: pics_save_to_png\n");
    }
}

#endif /* ifndef PICS_HEADER */
