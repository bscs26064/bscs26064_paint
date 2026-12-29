// Roll number: bscs26064
#include <fstream>
#include <cmath>
#ifndef PICTURE_H
#define PICTURE_H

struct Picture
{
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

// Function for new blank(white) canvas
void new_canvas(Picture &img, int width, int height, int r, int g, int b);

// Function to load bmp image
bool load_bmp(Picture &img, const char *filename);

// Required function names (students choose parameters)

// Must implement the following functions. Use your own judgement for deciding arguments and or return type

// stretch
void stretch(Picture &img, int newW, int newH);

// scale
void scale(Picture &img, int percent);

// crop
void crop(Picture &img, int x1, int y1, int x2, int y2);

// border
void border(Picture &img, int thickness, int r, int g, int b);

// frame
bool frame(Picture &img, int thickness, int r, int g, int b);

// mirror
void mirror(Picture &img, bool horizontal);

// text
void text(Picture &img, const char *str, int x, int y, int size, int r, int g, int b);

// shape
void shape(Picture &img, int cx, int cy, int radius, int sides, bool filled, int thickness, int r, int g, int b);

// rectangle
void rectangle(Picture &img, int x1, int y1, int x2, int y2, bool filled, int thickness, int r, int g, int b);

// circle
void circle(Picture &img, int cx, int cy, int radius, bool filled, int thickness, int r, int g, int b);

// triangle
void triangle(Picture &img, int x1, int y1, int x2, int y2, int x3, int y3, bool filled, int thickness, int r, int g, int b);

// arc
void arc(Picture &img, int cx, int cy, int radius, int startDeg, int endDeg, int thickness, int r, int g, int b);

// line
void line(Picture &img, int x1, int y1, int x2, int y2, int thickness, int r, int g, int b);

// read_number
bool read_number(Picture &img, const char *prompt, int &value, bool hasDefault = false);

// read_text
bool read_text(Picture &img, const char *prompt, char *out, int maxLen);

// tint
void tint(Picture &img, int r, int g, int b, int strength);

// grey
void grey(Picture &img);

// red
void red(Picture &img);

#endif // PICTURE_H