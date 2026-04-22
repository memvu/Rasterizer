#include <stdint.h>
#include <stdio.h>

#define WIDTH 800
#define HEIGHT 400

// array of colors for each pixel, assuming color format is AARRGGBB
uint32_t framebuffer[WIDTH * HEIGHT];

typedef struct {
   int x;
   int y;
   uint32_t color;
} vertex;

unsigned char get_r(int x, int y) {
   return (framebuffer[y * WIDTH + x] >> 16) & 0xff;
}

unsigned char get_g(int x, int y) {
   return (framebuffer[y * WIDTH + x] >> 8) & 0xff;
}

unsigned char get_b(int x, int y) {
   return framebuffer[y * WIDTH + x] & 0xff;
}

void swap_vertex(vertex *x, vertex *y);
void set_color(int x, int y, uint32_t color);
int linear_interpolate(int start, int end, float percent);
uint32_t interpolate_color(uint32_t start_color, uint32_t end_color, float percent);

// this function assumes start_vert.x < end_vert.x
void scanline_fill(vertex start_vert, vertex end_vert);
void rasterize(vertex v1, vertex v2, vertex v3);

int main() {
   vertex v1 = {-100, 100, 0xFF00FF00};
   vertex v2 = {500, 150, 0xFFFF0000};
   vertex v3 = {200, 350, 0xFF0000ff};

   // passing mock colors
   rasterize(v1, v2, v3);

   // print to output.ppm
   const char *output_path = "output.ppm";
   FILE *f = fopen(output_path, "wb");
   fprintf(f, "P6\n");
   fprintf(f, "%d %d\n", WIDTH, HEIGHT);
   fprintf(f, "255\n");
   for (int y = 0; y < HEIGHT; ++y) {
      for (int x = 0; x < WIDTH; ++x) {
         fputc(get_r(x, y), f);
         fputc(get_g(x, y), f);
         fputc(get_b(x, y), f);
      }
   }

   fclose(f);
   printf("Generated %s\n", output_path);
   printf("To open, run:\n");
   printf("open %s\n", output_path);

   return 0;
}

void swap_vertex(vertex *x, vertex *y) {
   vertex temp = *x;
   *x = *y;
   *y = temp;
}

void set_color(int x, int y, uint32_t color) {
   if (x >= 0 && y >= 0 && x < WIDTH && y < HEIGHT)
      framebuffer[y * WIDTH + x] = color;
}

int linear_interpolate(int start, int end, float percent) {
   return start + (end - start) * percent;
}

uint32_t interpolate_color(uint32_t start_color, uint32_t end_color, float percent) {
   int r_start = (start_color >> 16) & 0xFF;
   int g_start = (start_color >> 8) & 0xFF;
   int b_start = start_color & 0xFF;

   int r_end = (end_color >> 16) & 0xFF;
   int g_end = (end_color >> 8) & 0xFF;
   int b_end = end_color & 0xFF;

   uint32_t new_r = linear_interpolate(r_start, r_end, percent);
   uint32_t new_g = linear_interpolate(g_start, g_end, percent);
   uint32_t new_b = linear_interpolate(b_start, b_end, percent);

   // 0xFF for alpha value
   return (0xFF << 24) | (new_r << 16) | (new_g << 8) | new_b;
}

void scanline_fill(vertex start_vert, vertex end_vert) {
   uint32_t start_color = start_vert.color;
   uint32_t end_color = end_vert.color;

   int y = start_vert.y;
   int start_x = start_vert.x;
   int end_x = end_vert.x;

   int width = end_x - start_x;

   for (int x = start_x; x <= end_x; ++x) {
      float progress = (width == 0) ? 1.0f : (float)(x - start_x) / width;
      set_color(x, y, interpolate_color(start_color, end_color, progress));
   }
}

void rasterize(vertex v1, vertex v2, vertex v3) {
   // sort so that v1, v2, v3 are at the top, middle, bottom, respectively
   if (v1.y > v2.y)
      swap_vertex(&v1, &v2);
   if (v1.y > v3.y)
      swap_vertex(&v1, &v3);
   if (v2.y > v3.y)
      swap_vertex(&v2, &v3);

   uint32_t c1 = v1.color;
   uint32_t c2 = v2.color;
   uint32_t c3 = v3.color;

   int total_height = v3.y - v1.y;

   // Perform scanline on each level
   for (int y = v1.y; y <= v3.y; ++y) {
      int is_bottom_half = (y > v2.y) || (v1.y == v2.y);

      // height of the current segment (whether it's the bottom half or not)
      int current_height = is_bottom_half ? (v3.y - v2.y) : (v2.y - v1.y);

      // progress of the side that runs straight from v1 to v3.
      float progress_long = (total_height == 0) ? 1.0f : (float)(y - v1.y) / total_height;

      // porgress of the side that is segmented (.i.e contains the middle vertex)
      float progress_short =
          (current_height == 0) ? 1.0f : (float)(y - (is_bottom_half ? v2.y : v1.y)) / current_height;

      int start_x = linear_interpolate(v1.x, v3.x, progress_long);
      int end_x =
          linear_interpolate(is_bottom_half ? v2.x : v1.x, is_bottom_half ? v3.x : v2.x, progress_short);

      uint32_t start_color = interpolate_color(c1, c3, progress_long);
      uint32_t end_color =
          interpolate_color(is_bottom_half ? c2 : c1, is_bottom_half ? c3 : c2, progress_short);

      // swap if start_x > end_x
      if (start_x > end_x) {
         int temp = start_x;
         start_x = end_x;
         end_x = temp;

         uint32_t temp_c = start_color;
         start_color = end_color;
         end_color = temp_c;
      }

      scanline_fill((vertex){start_x, y, start_color}, (vertex){end_x, y, end_color});
   }
}
