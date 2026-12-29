// Roll number: bscs26064
#ifndef BONUS_H
#define BONUS_H

#include "picture.h"

const int SLIDER_X = 22;
const int SLIDER_W = 160;
const int SLIDER_H = 14;
const int SLIDER_GAP = 22;

void flood_fill(Picture &img, int x, int y, int r, int g, int b, int tolerance);
void get_pixel_colour(const Picture &img, int x, int y, int &r, int &g, int &b);
bool save_bmp(const Picture &img, const char *filename);
void pixelate(Picture &img, int block);

void draw_sliders(Picture &img, int y0, const int col[3]);
int slider_channel(int mx, int my, int y0);
int slider_value(int mx);

#endif