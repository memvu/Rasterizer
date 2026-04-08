#include <stdint.h>
#include <stdio.h>

#define WIDTH 800
#define HEIGHT 400

uint32_t framebuffer[WIDTH * HEIGHT];

typedef struct {
   int x;
   int y;
} vertex;

void set_color(int x, int y, uint32_t color);
uint32_t interpolate_color(uint32_t start_color, uint32_t end_color, float percent);
void scanline_fill(vertex start_vert, vertex end_vert, uint32_t start_color, uint32_t end_color);
void rasterize(vertex v1, vertex v2, vertex v3, uint32_t c1, uint32_t c2, uint32_t c3);

int main() {
   vertex v0 = {100, 100};
   vertex v1 = {500, 150};
   vertex v2 = {300, 500};

   // passing mock colors
   rasterize(v0, v1, v2, 0xFF00, 0xFF0000, 0xFF000000);

   return 0;
}

void set_color(int x, int y, uint32_t color) {
   framebuffer[y * WIDTH + x] = color;
}
