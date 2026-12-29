// Roll number: bscs26064
#include "picture.h"
#include "helper.h"
#include <cmath>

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

bool load_bmp(Picture &img, const char *filename)
{
    std::ifstream file(filename, std::ios::binary);
    if (!file)
        return false;
    unsigned char h[54];
    file.read(reinterpret_cast<char *>(h), 54);
    if (!file)
        return false;
    if (h[0] != 'B' || h[1] != 'M')
        return false;

    int dataOffset = h[10] | (h[11] << 8) | (h[12] << 16) | (h[13] << 24);
    int width = h[18] | (h[19] << 8) | (h[20] << 16) | (h[21] << 24);
    int height = h[22] | (h[23] << 8) | (h[24] << 16) | (h[25] << 24);
    int bitsPerPixel = h[28] | (h[29] << 8);
    int compression = h[30] | (h[31] << 8) | (h[32] << 16) | (h[33] << 24);

    if (bitsPerPixel != 24 || compression != 0)
        return false;

    bool bottomUp = true;
    if (height < 0)
    {
        height = -height;
        bottomUp = false;
    }
    if (width <= 0 || height <= 0 || width > 1000 || height > 1000)
        return false;
    int rowSize = ((width * 3 + 3) / 4) * 4;

    unsigned char row[3000];
    int i = 0;
    while (i < height)
    {
        file.seekg(dataOffset + i * rowSize, std::ios::beg);
        file.read(reinterpret_cast<char *>(row), rowSize);
        if (!file)
            return false;

        int y = bottomUp ? (height - 1 - i) : i;
        int x = 0;
        while (x < width)
        {
            img.pic[y][x][0] = row[x * 3 + 2];
            img.pic[y][x][1] = row[x * 3 + 1];
            img.pic[y][x][2] = row[x * 3];
            x++;
        }
        i++;
    }

    img.W = width;
    img.H = height;
    return true;
}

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

void crop(Picture &img, int x1, int y1, int x2, int y2)
{
    if (x1 > x2)
    {
        int t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y1 > y2)
    {
        int t = y1;
        y1 = y2;
        y2 = t;
    }

    if (x1 < 0)
        x1 = 0;
    if (y1 < 0)
        y1 = 0;
    if (x2 >= img.W)
        x2 = img.W - 1;
    if (y2 >= img.H)
        y2 = img.H - 1;

    int newW = x2 - x1 + 1;
    int newH = y2 - y1 + 1;

    if (newW < 100 || newH < 100)
        return;

    int y = 0;
    while (y < newH)
    {
        int x = 0;
        while (x < newW)
        {
            int c = 0;
            while (c < 3)
            {
                img.pic[y][x][c] = img.pic[y + y1][x + x1][c];
                c++;
            }
            x++;
        }
        y++;
    }

    img.W = newW;
    img.H = newH;
}

void border(Picture &img, int thickness, int r, int g, int b)
{
    if (thickness < 1)
        thickness = 1;
    int maxT = (img.W < img.H ? img.W : img.H) / 2;
    if (thickness > maxT)
        thickness = maxT;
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

    int y = 0;
    while (y < img.H)
    {
        int x = 0;
        while (x < img.W)
        {
            if (x < thickness || x >= img.W - thickness ||
                y < thickness || y >= img.H - thickness)
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
        y++;
    }
}

bool frame(Picture &img, int thickness, int r, int g, int b)
{
    if (thickness < 1)
        thickness = 1;
    int biggest = img.W > img.H ? img.W : img.H;
    int maxT = (1000 - biggest) / 2;
    if (maxT < 1)
        return false;
    if (thickness > maxT)
        thickness = maxT;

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

    int oldW = img.W;
    int oldH = img.H;
    int newW = oldW + 2 * thickness;
    int newH = oldH + 2 * thickness;
    int y = oldH - 1;
    while (y >= 0)
    {
        int x = oldW - 1;
        while (x >= 0)
        {
            int c = 0;
            while (c < 3)
            {
                img.pic[y + thickness][x + thickness][c] = img.pic[y][x][c];
                c++;
            }
            x--;
        }
        y--;
    }

    img.W = newW;
    img.H = newH;
    y = 0;
    while (y < newH)
    {
        int x = 0;
        while (x < newW)
        {
            bool inFrame = (x < thickness || x >= newW - thickness ||
                            y < thickness || y >= newH - thickness);
            if (inFrame)
            {
                bool nearPicture = (x >= thickness - 2 && x < newW - thickness + 2 &&
                                    y >= thickness - 2 && y < newH - thickness + 2);
                if (nearPicture)
                {
                    img.pic[y][x][0] = r / 2;
                    img.pic[y][x][1] = g / 2;
                    img.pic[y][x][2] = b / 2;
                }
                else
                {
                    img.pic[y][x][0] = r;
                    img.pic[y][x][1] = g;
                    img.pic[y][x][2] = b;
                }
            }
            x++;
        }
        y++;
    }
    return true;
}

void mirror(Picture &img, bool horizontal)
{
    if (horizontal)
    {
        int y = 0;
        while (y < img.H)
        {
            int x = 0;
            while (x < img.W / 2)
            {
                int opp = img.W - 1 - x;
                int c = 0;
                while (c < 3)
                {
                    unsigned char t = img.pic[y][x][c];
                    img.pic[y][x][c] = img.pic[y][opp][c];
                    img.pic[y][opp][c] = t;
                    c++;
                }
                x++;
            }
            y++;
        }
    }
    else
    {
        int y = 0;
        while (y < img.H / 2)
        {
            int opp = img.H - 1 - y;
            int x = 0;
            while (x < img.W)
            {
                int c = 0;
                while (c < 3)
                {
                    unsigned char t = img.pic[y][x][c];
                    img.pic[y][x][c] = img.pic[opp][x][c];
                    img.pic[opp][x][c] = t;
                    c++;
                }
                x++;
            }
            y++;
        }
    }
}

static const char FONT_CHARS[] = " !,-.:?0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
static const unsigned char FONT[43][7] = {
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, // space
    {0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04}, // !
    {0x00, 0x00, 0x00, 0x00, 0x0C, 0x04, 0x08}, // ,
    {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00}, // -
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C}, // .
    {0x00, 0x0C, 0x0C, 0x00, 0x0C, 0x0C, 0x00}, // :
    {0x0E, 0x11, 0x01, 0x02, 0x04, 0x00, 0x04}, // ?
    {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E}, // 0
    {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E}, // 1
    {0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F}, // 2
    {0x1F, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0E}, // 3
    {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02}, // 4
    {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E}, // 5
    {0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E}, // 6
    {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08}, // 7
    {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}, // 8
    {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C}, // 9
    {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}, // A
    {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E}, // B
    {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E}, // C
    {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E}, // D
    {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}, // E
    {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10}, // F
    {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F}, // G
    {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}, // H
    {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E}, // I
    {0x07, 0x02, 0x02, 0x02, 0x02, 0x12, 0x0C}, // J
    {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11}, // K
    {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F}, // L
    {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11}, // M
    {0x11, 0x11, 0x19, 0x15, 0x13, 0x11, 0x11}, // N
    {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}, // O
    {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10}, // P
    {0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D}, // Q
    {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11}, // R
    {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E}, // S
    {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}, // T
    {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}, // U
    {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04}, // V
    {0x11, 0x11, 0x11, 0x15, 0x15, 0x15, 0x0A}, // W
    {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11}, // X
    {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04}, // Y
    {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F}  // Z
};
void text(Picture &img, const char *str, int x, int y, int size, int r, int g, int b)
{
    if (size < 1)
        size = 1;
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

    int i = 0;
    while (str[i] != '\0')
    {
        char ch = str[i];
        if (ch >= 'a' && ch <= 'z')
            ch = ch - 'a' + 'A';
        int index = 6;
        int k = 0;
        while (FONT_CHARS[k] != '\0')
        {
            if (FONT_CHARS[k] == ch)
            {
                index = k;
                break;
            }
            k++;
        }

        int charX = x + i * 6 * size;

        int row = 0;
        while (row < 7)
        {
            int col = 0;
            while (col < 5)
            {
                bool on = (FONT[index][row] >> (4 - col)) & 1;
                if (on)
                {
                    int dy = 0;
                    while (dy < size)
                    {
                        int dx = 0;
                        while (dx < size)
                        {
                            int px = charX + col * size + dx;
                            int py = y + row * size + dy;
                            if (px >= 0 && px < img.W && py >= 0 && py < img.H)
                            {
                                img.pic[py][px][0] = r;
                                img.pic[py][px][1] = g;
                                img.pic[py][px][2] = b;
                            }
                            dx++;
                        }
                        dy++;
                    }
                }
                col++;
            }
            row++;
        }
        i++;
    }
}

void shape(Picture &img, int cx, int cy, int radius, int sides, bool filled, int thickness, int r, int g, int b)
{
    if (radius < 1)
        return;
    if (sides < 3)
        sides = 3;
    if (sides > 20)
        sides = 20;
    if (thickness < 1)
        thickness = 1;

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

    const double PI = 3.14159265358979;
    double vx[20];
    double vy[20];
    int k = 0;
    while (k < sides)
    {
        double angle = -PI / 2 + 2 * PI * k / sides;
        vx[k] = cx + radius * cos(angle);
        vy[k] = cy + radius * sin(angle);
        k++;
    }
    int x1 = cx - radius;
    int x2 = cx + radius;
    int y1 = cy - radius;
    int y2 = cy + radius;
    if (x1 < 0)
        x1 = 0;
    if (y1 < 0)
        y1 = 0;
    if (x2 >= img.W)
        x2 = img.W - 1;
    if (y2 >= img.H)
        y2 = img.H - 1;

    int y = y1;
    while (y <= y2)
    {
        int x = x1;
        while (x <= x2)
        {
            double minD = 1e9;
            int e = 0;
            while (e < sides)
            {
                int next = (e + 1) % sides;
                double ex = vx[next] - vx[e];
                double ey = vy[next] - vy[e];
                double len = sqrt(ex * ex + ey * ey);
                double d = (ex * (y - vy[e]) - ey * (x - vx[e])) / len;
                if (d < minD)
                    minD = d;
                e++;
            }
            if (minD >= 0 && (filled || minD < thickness))
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
        y++;
    }
}

void rectangle(Picture &img, int x1, int y1, int x2, int y2, bool filled, int thickness, int r, int g, int b)
{
    if (x1 > x2)
    {
        int t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y1 > y2)
    {
        int t = y1;
        y1 = y2;
        y2 = t;
    }

    if (thickness < 1)
        thickness = 1;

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
    int startY = y1 < 0 ? 0 : y1;
    int endY = y2 >= img.H ? img.H - 1 : y2;
    int startX = x1 < 0 ? 0 : x1;
    int endX = x2 >= img.W ? img.W - 1 : x2;

    int y = startY;
    while (y <= endY)
    {
        int x = startX;
        while (x <= endX)
        {
            bool onEdge = (x < x1 + thickness || x > x2 - thickness ||
                           y < y1 + thickness || y > y2 - thickness);
            if (filled || onEdge)
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
        y++;
    }
}

void circle(Picture &img, int cx, int cy, int radius, bool filled, int thickness, int r, int g, int b)
{
    if (radius < 1)
        return;
    if (thickness < 1)
        thickness = 1;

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

    int x1 = cx - radius;
    int x2 = cx + radius;
    int y1 = cy - radius;
    int y2 = cy + radius;
    if (x1 < 0)
        x1 = 0;
    if (y1 < 0)
        y1 = 0;
    if (x2 >= img.W)
        x2 = img.W - 1;
    if (y2 >= img.H)
        y2 = img.H - 1;

    int outer = radius * radius;
    int innerR = radius - thickness;
    int inner = innerR > 0 ? innerR * innerR : -1;

    int y = y1;
    while (y <= y2)
    {
        int x = x1;
        while (x <= x2)
        {
            int dx = x - cx;
            int dy = y - cy;
            int d = dx * dx + dy * dy;
            if (d <= outer && (filled || d >= inner))
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
        y++;
    }
}

void triangle(Picture &img, int x1, int y1, int x2, int y2, int x3, int y3, bool filled, int thickness, int r, int g, int b)
{
    if (thickness < 1)
        thickness = 1;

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

    double vx[3] = {(double)x1, (double)x2, (double)x3};
    double vy[3] = {(double)y1, (double)y2, (double)y3};
    double area2 = (vx[1] - vx[0]) * (vy[2] - vy[0]) - (vy[1] - vy[0]) * (vx[2] - vx[0]);
    if (area2 == 0)
        return;
    double sign = area2 > 0 ? 1.0 : -1.0;

    int minX = x1, maxX = x1, minY = y1, maxY = y1;
    if (x2 < minX)
        minX = x2;
    if (x3 < minX)
        minX = x3;
    if (x2 > maxX)
        maxX = x2;
    if (x3 > maxX)
        maxX = x3;
    if (y2 < minY)
        minY = y2;
    if (y3 < minY)
        minY = y3;
    if (y2 > maxY)
        maxY = y2;
    if (y3 > maxY)
        maxY = y3;

    if (minX < 0)
        minX = 0;
    if (minY < 0)
        minY = 0;
    if (maxX >= img.W)
        maxX = img.W - 1;
    if (maxY >= img.H)
        maxY = img.H - 1;

    int y = minY;
    while (y <= maxY)
    {
        int x = minX;
        while (x <= maxX)
        {
            double minD = 1e9;
            int e = 0;
            while (e < 3)
            {
                int next = (e + 1) % 3;
                double ex = vx[next] - vx[e];
                double ey = vy[next] - vy[e];
                double len = sqrt(ex * ex + ey * ey);
                double d = sign * (ex * (y - vy[e]) - ey * (x - vx[e])) / len;
                if (d < minD)
                    minD = d;
                e++;
            }

            if (minD >= 0 && (filled || minD < thickness))
            {
                img.pic[y][x][0] = r;
                img.pic[y][x][1] = g;
                img.pic[y][x][2] = b;
            }
            x++;
        }
        y++;
    }
}

void arc(Picture &img, int cx, int cy, int radius, int startDeg, int endDeg, int thickness, int r, int g, int b)
{
    if (radius < 1)
        return;
    if (thickness < 1)
        thickness = 1;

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

    startDeg = ((startDeg % 360) + 360) % 360;
    endDeg = ((endDeg % 360) + 360) % 360;
    int span = endDeg - startDeg;
    if (span <= 0)
        span += 360;

    const double PI = 3.14159265358979;
    int x1 = cx - radius;
    int x2 = cx + radius;
    int y1 = cy - radius;
    int y2 = cy + radius;
    if (x1 < 0)
        x1 = 0;
    if (y1 < 0)
        y1 = 0;
    if (x2 >= img.W)
        x2 = img.W - 1;
    if (y2 >= img.H)
        y2 = img.H - 1;

    int outer = radius * radius;
    int innerR = radius - thickness;
    int inner = innerR > 0 ? innerR * innerR : -1;

    int y = y1;
    while (y <= y2)
    {
        int x = x1;
        while (x <= x2)
        {
            int dx = x - cx;
            int dy = y - cy;
            int d = dx * dx + dy * dy;

            if (d <= outer && d >= inner)
            {
                double ang = atan2((double)(-dy), (double)dx) * 180.0 / PI;
                if (ang < 0)
                    ang += 360;
                double from = ang - startDeg;
                if (from < 0)
                    from += 360;

                if (from <= span)
                {
                    img.pic[y][x][0] = r;
                    img.pic[y][x][1] = g;
                    img.pic[y][x][2] = b;
                }
            }
            x++;
        }
        y++;
    }
}

void line(Picture &img, int x1, int y1, int x2, int y2, int thickness, int r, int g, int b)
{
    if (thickness < 1)
        thickness = 1;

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
    int dx = x2 - x1;
    int dy = y2 - y1;
    int adx = dx < 0 ? -dx : dx;
    int ady = dy < 0 ? -dy : dy;
    int steps = adx > ady ? adx : ady;

    int half = thickness / 2;

    int i = 0;
    while (i <= steps)
    {
        int x = steps == 0 ? x1 : x1 + (int)((double)dx * i / steps + (dx < 0 ? -0.5 : 0.5));
        int y = steps == 0 ? y1 : y1 + (int)((double)dy * i / steps + (dy < 0 ? -0.5 : 0.5));

        int by = -half;
        while (by < thickness - half)
        {
            int bx = -half;
            while (bx < thickness - half)
            {
                int px = x + bx;
                int py = y + by;
                if (px >= 0 && px < img.W && py >= 0 && py < img.H)
                {
                    img.pic[py][px][0] = r;
                    img.pic[py][px][1] = g;
                    img.pic[py][px][2] = b;
                }
                bx++;
            }
            by++;
        }
        i++;
    }
}

void tint(Picture &img, int r, int g, int b, int strength)
{
    if (strength < 0)
        strength = 0;
    if (strength > 100)
        strength = 100;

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

    int y = 0;
    while (y < img.H)
    {
        int x = 0;
        while (x < img.W)
        {
            img.pic[y][x][0] = img.pic[y][x][0] + (r - img.pic[y][x][0]) * strength / 100;
            img.pic[y][x][1] = img.pic[y][x][1] + (g - img.pic[y][x][1]) * strength / 100;
            img.pic[y][x][2] = img.pic[y][x][2] + (b - img.pic[y][x][2]) * strength / 100;
            x++;
        }
        y++;
    }
}

void grey(Picture &img)
{
    int y = 0;
    while (y < img.H)
    {
        int x = 0;
        while (x < img.W)
        {
            int r = img.pic[y][x][0];
            int g = img.pic[y][x][1];
            int b = img.pic[y][x][2];
            int value = (r * 30 + g * 59 + b * 11) / 100;

            img.pic[y][x][0] = value;
            img.pic[y][x][1] = value;
            img.pic[y][x][2] = value;
            x++;
        }
        y++;
    }
}

void red(Picture &img)
{
    int y = 0;
    while (y < img.H)
    {
        int x = 0;
        while (x < img.W)
        {
            img.pic[y][x][1] = 0;
            img.pic[y][x][2] = 0;
            x++;
        }
        y++;
    }
}

static unsigned char under[80][700][3];

static void save_under(const Picture &img, int x0, int y0, int w, int h)
{
    int y = 0;
    while (y < h)
    {
        int x = 0;
        while (x < w)
        {
            int px = x0 + x;
            int py = y0 + y;
            if (px >= 0 && px < img.W && py >= 0 && py < img.H)
            {
                int c = 0;
                while (c < 3)
                {
                    under[y][x][c] = img.pic[py][px][c];
                    c++;
                }
            }
            x++;
        }
        y++;
    }
}

static void restore_under(Picture &img, int x0, int y0, int w, int h)
{
    int y = 0;
    while (y < h)
    {
        int x = 0;
        while (x < w)
        {
            int px = x0 + x;
            int py = y0 + y;
            if (px >= 0 && px < img.W && py >= 0 && py < img.H)
            {
                int c = 0;
                while (c < 3)
                {
                    img.pic[py][px][c] = under[y][x][c];
                    c++;
                }
            }
            x++;
        }
        y++;
    }
}

static void draw_box(Picture &img, int bx, int by, int bw,
                     const char *prompt, const char *shown, const char *hint)
{
    rectangle(img, bx, by, bx + bw - 1, by + 75, true, 1, 255, 255, 255);
    rectangle(img, bx, by, bx + bw - 1, by + 75, false, 3, 0, 0, 0);
    text(img, prompt, bx + 10, by + 8, 2, 0, 0, 0);
    text(img, shown, bx + 10, by + 32, 2, 200, 0, 0);
    text(img, hint, bx + 10, by + 60, 1, 90, 90, 90);
}

bool read_number(Picture &img, const char *prompt, int &value, bool hasDefault)
{
    char buf[8];
    int len = 0;
    buf[0] = '\0';

    if (hasDefault && value >= 0 && value <= 9999999)
    {
        char digits[8];
        int d = 0;
        int v = value;
        if (v == 0)
        {
            digits[d] = '0';
            d++;
        }
        while (v > 0)
        {
            digits[d] = '0' + v % 10;
            d++;
            v = v / 10;
        }
        while (d > 0)
        {
            d--;
            buf[len] = digits[d];
            len++;
        }
        buf[len] = '\0';
    }

    int plen = 0;
    while (prompt[plen] != '\0')
        plen++;
    int bw = (plen + 1) * 12 + 20;
    if (bw < 300)
        bw = 300;
    if (bw > 690)
        bw = 690;
    int bx = (img.W - bw) / 2;
    if (bx < 0)
        bx = 0;
    int by = (img.H - 76) / 3;
    if (by < 0)
        by = 0;

    save_under(img, bx, by, bw, 76);

    bool accepted = false;
    while (true)
    {
        draw_box(img, bx, by, bw, prompt, buf, "ENTER = OK   ESC = CANCEL");
        rectangle(img, bx + 10 + len * 12, by + 48, bx + 19 + len * 12, by + 49, true, 1, 200, 0, 0);

        bool open = display(img, 60);
        restore_under(img, bx, by, bw, 76);
        if (!open)
            break;

        int k = 0;
        while (k <= 9)
        {
            if ((is_key_pressed('0' + k) || is_key_pressed(320 + k)) && len < 7)
            {
                buf[len] = '0' + k;
                len++;
                buf[len] = '\0';
            }
            k++;
        }
        if ((is_key_pressed(45) || is_key_pressed(333)) && len == 0)
        {
            buf[0] = '-';
            len = 1;
            buf[1] = '\0';
        }
        if (is_key_pressed(259) && len > 0)
        {
            len--;
            buf[len] = '\0';
        }
        if (is_key_pressed(256))
            break;

        if (is_key_pressed(257) || is_key_pressed(335))
        {
            bool hasDigit = len > 1 || (len == 1 && buf[0] != '-');
            if (hasDigit)
            {
                int sign = 1;
                int start = 0;
                if (buf[0] == '-')
                {
                    sign = -1;
                    start = 1;
                }
                int number = 0;
                int j = start;
                while (j < len)
                {
                    number = number * 10 + (buf[j] - '0');
                    j++;
                }
                value = sign * number;
                accepted = true;
                break;
            }
        }
    }
    return accepted;
}

bool read_text(Picture &img, const char *prompt, char *out, int maxLen)
{
    if (maxLen < 2)
        return false;
    if (maxLen > 100)
        maxLen = 100;

    char buf[100];
    int len = 0;
    buf[0] = '\0';

    int plen = 0;
    while (prompt[plen] != '\0')
        plen++;
    int bw = 24 * 12 + 30;
    if ((plen + 1) * 12 + 20 > bw)
        bw = (plen + 1) * 12 + 20;
    if (bw > 690)
        bw = 690;
    int bx = (img.W - bw) / 2;
    if (bx < 0)
        bx = 0;
    int by = (img.H - 76) / 3;
    if (by < 0)
        by = 0;

    save_under(img, bx, by, bw, 76);

    bool accepted = false;
    while (true)
    {
        char shown[26];
        int start = len > 24 ? len - 24 : 0;
        int n = 0;
        while (start + n < len)
        {
            shown[n] = buf[start + n];
            n++;
        }
        shown[n] = '\0';

        draw_box(img, bx, by, bw, prompt, shown, "ENTER = OK   ESC = CANCEL");
        rectangle(img, bx + 10 + n * 12, by + 48, bx + 19 + n * 12, by + 49, true, 1, 200, 0, 0);

        bool open = display(img, 60);
        restore_under(img, bx, by, bw, 76);
        if (!open)
            break;

        bool shift = is_key_down(340) || is_key_down(344);

        int k = 0;
        while (k < 26)
        {
            if (is_key_pressed('A' + k) && len < maxLen - 1)
            {
                buf[len] = shift ? ('A' + k) : ('a' + k);
                len++;
                buf[len] = '\0';
            }
            k++;
        }
        k = 0;
        while (k <= 9)
        {
            if (is_key_pressed('0' + k) && len < maxLen - 1)
            {
                buf[len] = '0' + k;
                len++;
                buf[len] = '\0';
            }
            k++;
        }
        if (is_key_pressed(32) && len < maxLen - 1)
        {
            buf[len] = ' ';
            len++;
            buf[len] = '\0';
        }
        if (is_key_pressed(46) && len < maxLen - 1)
        {
            buf[len] = '.';
            len++;
            buf[len] = '\0';
        }
        if (is_key_pressed(44) && len < maxLen - 1)
        {
            buf[len] = ',';
            len++;
            buf[len] = '\0';
        }
        if (is_key_pressed(47) && len < maxLen - 1)
        {
            buf[len] = '/';
            len++;
            buf[len] = '\0';
        }
        if (is_key_pressed(45) && len < maxLen - 1)
        {
            buf[len] = shift ? '_' : '-';
            len++;
            buf[len] = '\0';
        }
        if (is_key_pressed(259) && len > 0)
        {
            len--;
            buf[len] = '\0';
        }
        if (is_key_pressed(256))
            break;
        if ((is_key_pressed(257) || is_key_pressed(335)) && len > 0)
        {
            int j = 0;
            while (j <= len)
            {
                out[j] = buf[j];
                j++;
            }
            accepted = true;
            break;
        }
    }
    return accepted;
}