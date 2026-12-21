// bscs26064
#ifndef PICTURE_H
#define PICTURE_H

struct Picture
{
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

// Function for new blank(white) canvas
void new_canvas(Picture &img, int width, int height, int r, int g, int b)
{
    if (width < 100)
        width = 100;
    if (width > 1000)
        width = 1000;
    if (height < 100)
        height = 100;
    if (height > 1000)
        height = 1000;

    img.W = width;
    img.H = height;

    int y = 0;
    while (y < img.H)
    {
        int x = 0;
        while (x < img.W)
        {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
            x++;
        }
        y++;
    }
}

// Required function names (students choose parameters)

// Must implement the following functions. Use your own judgement for deciding arguments and or return type

// stretch
void stretch(Picture &img, int newW, int newH)
{
    if (newW < 100)
        newW = 100;
    if (newW > 1000)
        newW = 1000;
    if (newH < 100)
        newH = 100;
    if (newH > 1000)
        newH = 1000;

    static Picture old;

    int oldW = img.W;
    int oldH = img.H;
    int y = 0;
    while (y < oldH)
    {
        int x = 0;
        while (x < oldW)
        {
            int c = 0;
            while (c < 3)
            {
                old.pic[y][x][c] = img.pic[y][x][c];
                c++;
            }
            x++;
        }
        y++;
    }
    img.W = newW;
    img.H = newH;
    y = 0;
    while (y < newH)
    {
        int srcY = y * oldH / newH;
        int x = 0;
        while (x < newW)
        {
            int srcX = x * oldW / newW;
            int c = 0;
            while (c < 3)
            {
                img.pic[y][x][c] = old.pic[srcY][srcX][c];
                c++;
            }
            x++;
        }
        y++;
    }
}
// scale
void scale(Picture &img, int percent)
{
    if (percent < 1)
        percent = 1;
    int newW = img.W * percent / 100;
    int newH = img.H * percent / 100;
    if (newW > 1000 || newH > 1000)
    {
        if (newW >= newH)
        {
            newH = newH * 1000 / newW;
            newW = 1000;
        }
        else
        {
            newW = newW * 1000 / newH;
            newH = 1000;
        }
    }
    if (newW < 100 || newH < 100)
    {
        if (newW <= newH)
        {
            newH = newH * 100 / newW;
            newW = 100;
        }
        else
        {
            newW = newW * 100 / newH;
            newH = 100;
        }
    }

    stretch(img, newW, newH);
}
// crop
// border
// frame
// mirror
// text
// shape
// rectangle
// circle
// triangle
// arc
// line
// read_number
// tint
// grey
// red

#endif // PICTURE_H