#include <stdint.h>
#include <stdio.h>

#define WIDTH 800
#define HEIGHT 400

// assume each element is in AARRGGBB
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

uint32_t interpolate_color(uint32_t start_color, uint32_t end_color, float percent) {
   int r_start = (start_color >> 16) & 0xFF;
   int g_start = (start_color >> 8) & 0xFF;
   int b_start = start_color & 0xFF;

   int r_end = (end_color >> 16) & 0xFF;
   int g_end = (end_color >> 8) & 0xFF;
   int b_end = end_color & 0xFF;

   uint32_t new_r = (uint32_t)(r_start + (r_end - r_start) * percent);
   uint32_t new_g = (uint32_t)(g_start + (g_end - g_start) * percent);
   uint32_t new_b = (uint32_t)(b_start + (b_end - b_start) * percent);

   // 0xFF for alpha value
   return (0xFF << 24) | (new_r << 16) | (new_g << 8) | new_b;
}
