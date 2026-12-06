#include "draw.h"
#include <cmath>

#define RGB32(r, g, b) static_cast<uint32_t>((((static_cast<uint32_t>(b) << 8) | g) << 8) | r)

void put_pixel32(SDL_Surface *surface, int x, int y, Uint32 pixel)
{
  assert(NULL != surface);
  assert(x < SCREEN_WIDTH);
  assert(y < SCREEN_HEIGHT);

  Uint32 *pixels = (Uint32 *)surface->pixels;
  pixels[(y * surface->w) + x] = pixel;
}

Uint32 get_pixel32(SDL_Surface *surface, int x, int y)
{
  assert(NULL != surface);
  assert(x < SCREEN_WIDTH);
  assert(y < SCREEN_HEIGHT);

  Uint32 *pixels = (Uint32 *)surface->pixels;
  return pixels[(y * surface->w) + x];
}

double R = 100;
double W = 75;
double side = 150;
double t_anim = 0;

int cx1 = SCREEN_WIDTH / 4;
int cy1 = SCREEN_HEIGHT / 2;
int cx2 = SCREEN_WIDTH * 3 / 4;
int cy2 = SCREEN_HEIGHT / 2 - 100;

void pixel(SDL_Surface *s, int x, int y, Uint32 color){
  if( x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT){
    put_pixel32(s, x, y, color);
  }
}

void draw_circle(SDL_Surface *s, int cx, int cy, double r){
    for (double a = 0; a < 6.2832; a = a + 0.002)
    {
        int x = cx + r * cos(a);
        int y = cy + r * sin(a);
        pixel(s, x, y, RGB32(255, 255, 255));
    }
}

void draw_square(SDL_Surface *s, int cx, int cy, double w){
    for (int i = -w; i <= w; i++)
    {
        pixel(s, cx + i, cy - w, RGB32(255, 255, 255));
        pixel(s, cx + i, cy + w, RGB32(255, 255, 255));
        pixel(s, cx - w, cy + i, RGB32(255, 255, 255));
        pixel(s, cx + w, cy + i, RGB32(255, 255, 255));
    }
}

int code(double x, double y){
  int c = 0;
  if (x < cx2 - W) c = c | 1;
  if (x > cx2 + W) c = c | 2;
  if (y < cy2 - W) c = c | 4;
  if (y > cy2 + W) c = c | 8;
  return c;
}

void draw_line(SDL_Surface *s, double x1, double y1, double x2, double y2){
  double dx = x2 - x1;
  double dy = y2 - y1;
  int n = (int)sqrt(dx * dx + dy * dy);

  for (int i = 0; i <= n; i++){
    double t = (double)i / n;
    double x = x1 + t * dx;
    double y = y1 + t * dy;

    double d = (x - cx1) * (x - cx1) + (y - cy1) * (y - cy1);

    bool in1 = (d <= R * R);
    bool in2 = (code(x, y) == 0);

    if (in1 || in2){
      pixel(s, (int)x, (int)y, RGB32(0, 255, 0));
    }
    else{
      if ((i / 6) % 2 == 0) pixel(s, (int)x, (int)y, RGB32(255, 0, 0));
    }
  }
}


void draw(SDL_Surface *s)
{
    SDL_FillRect(s, NULL, 0);

    int cx = SCREEN_WIDTH / 2;
    int cy = SCREEN_HEIGHT / 2;

    t_anim = t_anim + 0.0005;
    double sx = cx + 250 * sin(t_anim);
    double sy = cy;
    double angle = t_anim * 2;

    double h = side / 2;

    double px[4] = {-h, h, h, -h};
    double py[4] = {-h, -h, h, h};

    double vx[4];
    double vy[4];
    for (int i = 0; i < 4; i++)
    {
        vx[i] = sx + px[i] * cos(angle) - py[i] * sin(angle);
        vy[i] = sy + px[i] * sin(angle) + py[i] * cos(angle);
    }

    draw_circle(s, cx1, cy1, R);
    draw_square(s, cx2, cy2, W);

    for (int i = 0; i < 4; i++)
    {
        int next = i + 1;
        if (next == 4)
            next = 0;
        draw_line(s, vx[i], vy[i], vx[next], vy[next]);
    }
}
