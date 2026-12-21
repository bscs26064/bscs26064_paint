// bscs26064
#ifndef PICTURE_H
#define PICTURE_H

struct Picture
{
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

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
/*

Must implement the following functions. Use your own judgement for deciding arguments and or return type

stretch
scale
crop
border
frame
mirror
text
shape
rectangle
circle
triangle
arc
line
read_number
tint
grey
red

*/
#endif // PICTURE_H