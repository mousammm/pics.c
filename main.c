#include "pics.c"
#include <stdio.h>

#define WIDTH 800
#define HEIGHT 800

void pics_put_pixel(u32 *pixels, int pics_width, int pics_height, size_t x, size_t y, u32 color)
{
    if (!(x > pics_width || y > pics_height)) {
        pixels[y * pics_width + x] = color;
    }
}

void pics_fill_rect(u32 *pixels,
                    int pics_width, int pics_height, 
                    int rect_x, int rect_y,
                    int rect_width, int rect_height, 
                    u32 color)
{
    // TODO: implement this
}


u32 pixels[WIDTH*HEIGHT];

int main()
{
    pics_fill(pixels, WIDTH, HEIGHT, 0x990000FF); // AARRGGBB
    pics_fill_rect(pixels, WIDTH, HEIGHT, 50, 0, 200, 200, 0xFF000000);

    //pics_put_pixel(pixels, WIDTH, HEIGHT, 10, 10, 0xFF00FF00);

    pics_save_to_png(pixels, WIDTH, HEIGHT, "img.png");
    return 0;
}
