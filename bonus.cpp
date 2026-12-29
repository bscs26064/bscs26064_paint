// Roll number: bscs26064
#include "bonus.h"
#include <fstream>

static int fill_stack[1000000];

static int absd(int a)
{
    return a < 0 ? -a : a;
}

static void set_pixel(Picture &img, int x, int y, int r, int g, int b)
{
    img.pic[y][x][0] = r;
    img.pic[y][x][1] = g;
    img.pic[y][x][2] = b;
}

void flood_fill(Picture &img, int x, int y, int r, int g, int b, int tolerance)
{
    if (x < 0 || x >= img.W || y < 0 || y >= img.H)
        return;
    if (tolerance < 0)
        tolerance = 0;
    if (r < 0)
        r = 0;
    if (r > 255)
        r = 255;
    if (g < 0)
        g = 0;
    if (g > 255)
        g = 255;
    if (b < 0)
        b = 0;
    if (b > 255)
        b = 255;

    int tr = img.pic[y][x][0];
    int tg = img.pic[y][x][1];
    int tb = img.pic[y][x][2];

    if (absd(tr - r) <= tolerance && absd(tg - g) <= tolerance && absd(tb - b) <= tolerance)
        return;

    int dxs[4] = {1, -1, 0, 0};
    int dys[4] = {0, 0, 1, -1};

    set_pixel(img, x, y, r, g, b);
    fill_stack[0] = y * 1000 + x;
    int top = 1;

    while (top > 0)
    {
        top--;
        int cur = fill_stack[top];
        int cx = cur % 1000;
        int cy = cur / 1000;

        int d = 0;
        while (d < 4)
        {
            int nx = cx + dxs[d];
            int ny = cy + dys[d];
            if (nx >= 0 && nx < img.W && ny >= 0 && ny < img.H)
            {
                if (absd(img.pic[ny][nx][0] - tr) <= tolerance &&
                    absd(img.pic[ny][nx][1] - tg) <= tolerance &&
                    absd(img.pic[ny][nx][2] - tb) <= tolerance)
                {
                    set_pixel(img, nx, ny, r, g, b);
                    fill_stack[top] = ny * 1000 + nx;
                    top++;
                }
            }
            d++;
        }
    }
}

void get_pixel_colour(const Picture &img, int x, int y, int &r, int &g, int &b)
{
    if (x < 0 || x >= img.W || y < 0 || y >= img.H)
        return;
    r = img.pic[y][x][0];
    g = img.pic[y][x][1];
    b = img.pic[y][x][2];
}

static void put32(unsigned char *h, int pos, int v)
{
    h[pos] = v & 255;
    h[pos + 1] = (v >> 8) & 255;
    h[pos + 2] = (v >> 16) & 255;
    h[pos + 3] = (v >> 24) & 255;
}

bool save_bmp(const Picture &img, const char *filename)
{
    if (img.W < 1 || img.H < 1)
        return false;

    std::ofstream file(filename, std::ios::binary);
    if (!file)
        return false;

    int rowSize = ((img.W * 3 + 3) / 4) * 4;
    int dataSize = rowSize * img.H;

    unsigned char h[54];
    int i = 0;
    while (i < 54)
    {
        h[i] = 0;
        i++;
    }
    h[0] = 'B';
    h[1] = 'M';
    put32(h, 2, 54 + dataSize);
    put32(h, 10, 54);
    put32(h, 14, 40);
    put32(h, 18, img.W);
    put32(h, 22, img.H);
    h[26] = 1;
    h[28] = 24;
    put32(h, 34, dataSize);
    file.write(reinterpret_cast<char *>(h), 54);

    unsigned char row[3000];
    int y = img.H - 1;
    while (y >= 0)
    {
        int k = 0;
        while (k < rowSize)
        {
            row[k] = 0;
            k++;
        }
        int x = 0;
        while (x < img.W)
        {
            row[x * 3] = img.pic[y][x][2];
            row[x * 3 + 1] = img.pic[y][x][1];
            row[x * 3 + 2] = img.pic[y][x][0];
            x++;
        }
        file.write(reinterpret_cast<char *>(row), rowSize);
        y--;
    }

    return !file.fail();
}

void pixelate(Picture &img, int block)
{
    if (block < 2)
        block = 2;
    if (block > 100)
        block = 100;

    int by = 0;
    while (by < img.H)
    {
        int bh = img.H - by < block ? img.H - by : block;
        int bx = 0;
        while (bx < img.W)
        {
            int bw = img.W - bx < block ? img.W - bx : block;

            long sr = 0;
            long sg = 0;
            long sb = 0;
            int y = 0;
            while (y < bh)
            {
                int x = 0;
                while (x < bw)
                {
                    sr += img.pic[by + y][bx + x][0];
                    sg += img.pic[by + y][bx + x][1];
                    sb += img.pic[by + y][bx + x][2];
                    x++;
                }
                y++;
            }
            int count = bw * bh;
            int ar = (int)(sr / count);
            int ag = (int)(sg / count);
            int ab = (int)(sb / count);

            y = 0;
            while (y < bh)
            {
                int x = 0;
                while (x < bw)
                {
                    set_pixel(img, bx + x, by + y, ar, ag, ab);
                    x++;
                }
                y++;
            }
            bx += block;
        }
        by += block;
    }
}

static void number_text(char *out, int v)
{
    if (v < 0)
        v = 0;
    if (v > 255)
        v = 255;
    int n = 0;
    if (v >= 100)
    {
        out[n] = '0' + v / 100;
        n++;
    }
    if (v >= 10)
    {
        out[n] = '0' + (v / 10) % 10;
        n++;
    }
    out[n] = '0' + v % 10;
    n++;
    out[n] = '\0';
}

void draw_sliders(Picture &img, int y0, const int col[3])
{
    const char *names[3] = {"R", "G", "B"};
    int i = 0;
    while (i < 3)
    {
        int y = y0 + i * SLIDER_GAP;
        int v = col[i];
        if (v < 0)
            v = 0;
        if (v > 255)
            v = 255;
        int fw = v * (SLIDER_W - 1) / 255;

        int fr = i == 0 ? 220 : 40;
        int fg = i == 1 ? 180 : 40;
        int fb = i == 2 ? 230 : 40;

        text(img, names[i], 6, y + 4, 1, 0, 0, 0);
        rectangle(img, SLIDER_X, y, SLIDER_X + SLIDER_W - 1, y + SLIDER_H - 1, true, 1, 200, 200, 200);
        rectangle(img, SLIDER_X, y, SLIDER_X + fw, y + SLIDER_H - 1, true, 1, fr, fg, fb);
        rectangle(img, SLIDER_X, y, SLIDER_X + SLIDER_W - 1, y + SLIDER_H - 1, false, 1, 80, 80, 80);
        rectangle(img, SLIDER_X + fw - 2, y - 1, SLIDER_X + fw + 2, y + SLIDER_H, true, 1, 30, 30, 30);

        char num[4];
        number_text(num, v);
        text(img, num, SLIDER_X + SLIDER_W + 8, y + 4, 1, 0, 0, 0);
        i++;
    }
}

int slider_channel(int mx, int my, int y0)
{
    int i = 0;
    while (i < 3)
    {
        int y = y0 + i * SLIDER_GAP;
        if (my >= y - 1 && my <= y + SLIDER_H && mx >= SLIDER_X - 6 && mx <= SLIDER_X + SLIDER_W + 4)
            return i;
        i++;
    }
    return -1;
}

int slider_value(int mx)
{
    int v = (mx - SLIDER_X) * 255 / (SLIDER_W - 1);
    if (v < 0)
        v = 0;
    if (v > 255)
        v = 255;
    return v;
}