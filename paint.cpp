// Roll number: bscs26064
#include "picture.h"
#include "helper.h"
#include <cmath>
#include <cstring>

Picture canvas;
Picture screen;
Picture undoBuf;
bool undoValid = false;

const int PANEL_W = 200;
const int PANEL_H = 560;
const int MAX_VIS_W = 800;

enum
{
    B_BRUSH,
    B_LINE,
    B_RECT,
    B_CIRCLE,
    B_TRI,
    B_ARC,
    B_SHAPE,
    B_TEXT,
    B_CROP,
    B_OPEN,
    B_STRETCH,
    B_SCALE,
    B_MIRROR,
    B_FLIP,
    B_BORDER,
    B_FRAME,
    B_TINT,
    B_GREY,
    B_RED,
    B_NEW,
    B_UNDO,
    B_QUIT,
    B_COUNT
};

const char *LABELS[B_COUNT] = {
    "BRUSH", "LINE", "RECT", "CIRCLE", "TRI", "ARC", "SHAPE", "TEXT", "CROP",
    "OPEN", "STRETCH", "SCALE", "MIRROR", "FLIP", "BORDER", "FRAME",
    "TINT", "GREY", "RED", "NEW", "UNDO", "QUIT"};

const char *HINTS[9] = {
    "DRAG TO PAINT", "CLICK START AND END", "CLICK TWO CORNERS",
    "CLICK CENTRE THEN EDGE", "CLICK THREE CORNERS", "CLICK CENTRE THEN EDGE",
    "CLICK CENTRE THEN CORNER", "CLICK WHERE TEXT STARTS", "CLICK TWO CORNERS"};

const int PAL[12][3] = {
    {0, 0, 0}, {255, 255, 255}, {128, 128, 128}, {220, 0, 0}, {0, 160, 0}, {0, 0, 255}, {255, 230, 0}, {255, 140, 0}, {128, 0, 128}, {0, 200, 220}, {139, 69, 19}, {255, 105, 180}};

int tool = B_BRUSH;
int colIdx = 0;
int thick = 3;
bool fillOn = false;
int sides = 5;
int arcStart = 0, arcEnd = 180;
char textStr[100] = "";
int textSize = 3;

int clicks = 0;
Position pts[3];

char statusMsg[60] = "WELCOME. PICK A TOOL";

static int len_of(const char *s)
{
    int n = 0;
    while (s[n] != '\0')
        n++;
    return n;
}

static void set_msg(const char *m)
{
    int i = 0;
    while (m[i] != '\0' && i < 58)
    {
        statusMsg[i] = m[i];
        i++;
    }
    statusMsg[i] = '\0';
}

static void join_number(char *out, const char *base, int v)
{
    int n = 0;
    while (base[n] != '\0')
    {
        out[n] = base[n];
        n++;
    }
    char digits[12];
    int d = 0;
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
        out[n] = digits[d];
        n++;
    }
    out[n] = '\0';
}

static void save_undo()
{
    undoBuf.W = canvas.W;
    undoBuf.H = canvas.H;
    int y = 0;
    while (y < canvas.H)
    {
        memcpy(undoBuf.pic[y], canvas.pic[y], canvas.W * 3);
        y++;
    }
    undoValid = true;
}

static bool do_undo()
{
    if (!undoValid)
        return false;
    canvas.W = undoBuf.W;
    canvas.H = undoBuf.H;
    int y = 0;
    while (y < canvas.H)
    {
        memcpy(canvas.pic[y], undoBuf.pic[y], canvas.W * 3);
        y++;
    }
    undoValid = false;
    return true;
}

static int btn_x(int i) { return 4 + (i % 2) * 98; }
static int btn_y(int i) { return 8 + (i / 2) * 30; }

static void draw_button(int x, int y, int w, int h, const char *label, bool selected)
{
    if (selected)
        rectangle(screen, x, y, x + w - 1, y + h - 1, true, 1, 40, 100, 210);
    else
        rectangle(screen, x, y, x + w - 1, y + h - 1, true, 1, 245, 245, 245);
    rectangle(screen, x, y, x + w - 1, y + h - 1, false, 1, 80, 80, 80);

    int tw = len_of(label) * 12 - 2;
    int tx = x + (w - tw) / 2;
    int ty = y + (h - 14) / 2;
    if (selected)
        text(screen, label, tx, ty, 2, 255, 255, 255);
    else
        text(screen, label, tx, ty, 2, 0, 0, 0);
}

static void draw_panel()
{
    int i = 0;
    while (i < B_COUNT)
    {
        draw_button(btn_x(i), btn_y(i), 94, 26, LABELS[i], i == tool);
        i++;
    }

    i = 0;
    while (i < 12)
    {
        int x = 4 + (i % 4) * 48;
        int y = 346 + (i / 4) * 28;
        rectangle(screen, x, y, x + 43, y + 23, true, 1, PAL[i][0], PAL[i][1], PAL[i][2]);
        if (i == colIdx)
            rectangle(screen, x, y, x + 43, y + 23, false, 3, 0, 0, 0);
        else
            rectangle(screen, x, y, x + 43, y + 23, false, 1, 100, 100, 100);
        i++;
    }

    char tb[24];
    join_number(tb, "THICK: ", thick);
    draw_button(4, 436, 192, 26, tb, false);
    draw_button(4, 466, 192, 26, fillOn ? "FILL: ON" : "FILL: OFF", fillOn);

    text(screen, "TOOL:", 6, 502, 1, 60, 60, 60);
    text(screen, LABELS[tool], 42, 502, 1, 0, 0, 0);
    text(screen, HINTS[tool], 6, 516, 1, 60, 60, 60);
    text(screen, statusMsg, 6, 532, 1, 170, 0, 0);
}

static void compose()
{
    int visW = canvas.W;
    if (visW > MAX_VIS_W)
        visW = MAX_VIS_W;
    screen.W = visW + PANEL_W;
    screen.H = canvas.H > PANEL_H ? canvas.H : PANEL_H;

    memset(screen.pic, 170, sizeof(screen.pic));
    int y = 0;
    while (y < screen.H)
    {
        memset(screen.pic[y], 225, PANEL_W * 3);
        y++;
    }
    y = 0;
    while (y < canvas.H)
    {
        memcpy(screen.pic[y][PANEL_W], canvas.pic[y][0], visW * 3);
        y++;
    }

    draw_panel();

    int i = 0;
    while (i < clicks)
    {
        int mx = PANEL_W + pts[i].x;
        rectangle(screen, mx - 3, pts[i].y - 3, mx + 3, pts[i].y + 3, true, 1, 255, 0, 0);
        i++;
    }
}

static void select_tool(int id)
{
    if (id == B_ARC)
    {
        int a, b;
        if (!(read_number(screen, "Arc start angle", a) && read_number(screen, "Arc end angle", b)))
        {
            set_msg("CANCELLED");
            return;
        }
        arcStart = a;
        arcEnd = b;
    }
    else if (id == B_SHAPE)
    {
        int s;
        if (!read_number(screen, "Number of sides 3-20", s))
        {
            set_msg("CANCELLED");
            return;
        }
        if (s < 3)
            s = 3;
        if (s > 20)
            s = 20;
        sides = s;
    }
    else if (id == B_TEXT)
    {
        char t[100];
        int sz;
        if (!(read_text(screen, "Type your text", t, 100) && read_number(screen, "Text size 1-10", sz)))
        {
            set_msg("CANCELLED");
            return;
        }
        if (sz < 1)
            sz = 1;
        if (sz > 10)
            sz = 10;
        textSize = sz;
        int i = 0;
        while (t[i] != '\0')
        {
            textStr[i] = t[i];
            i++;
        }
        textStr[i] = '\0';
    }
    tool = id;
    clicks = 0;
    set_msg(HINTS[id]);
}

static void do_action(int id)
{
    int r = PAL[colIdx][0];
    int g = PAL[colIdx][1];
    int b = PAL[colIdx][2];

    if (id == B_OPEN)
    {
        char name[100];
        if (!read_text(screen, "File name, e.g. photo.bmp", name, 100))
        {
            set_msg("CANCELLED");
            return;
        }
        save_undo();
        if (load_bmp(canvas, name))
        {
            if (canvas.W > MAX_VIS_W)
                set_msg("LOADED. RIGHT PART HIDDEN");
            else
                set_msg("IMAGE LOADED");
        }
        else
        {
            do_undo();
            set_msg("COULD NOT OPEN FILE");
        }
    }
    else if (id == B_STRETCH)
    {
        int w, h;
        if (read_number(screen, "New width 100-800", w) && read_number(screen, "New height 100-1000", h))
        {
            if (w > MAX_VIS_W)
                w = MAX_VIS_W;
            save_undo();
            stretch(canvas, w, h);
            set_msg("STRETCHED");
        }
        else
            set_msg("CANCELLED");
    }
    else if (id == B_SCALE)
    {
        int p;
        if (read_number(screen, "Scale percent, 50 = half", p))
        {
            save_undo();
            scale(canvas, p);
            if (canvas.W > MAX_VIS_W)
                set_msg("SCALED. RIGHT PART HIDDEN");
            else
                set_msg("SCALED");
        }
        else
            set_msg("CANCELLED");
    }
    else if (id == B_MIRROR)
    {
        save_undo();
        mirror(canvas, true);
        set_msg("MIRRORED LEFT-RIGHT");
    }
    else if (id == B_FLIP)
    {
        save_undo();
        mirror(canvas, false);
        set_msg("FLIPPED TOP-BOTTOM");
    }
    else if (id == B_BORDER)
    {
        int t;
        if (read_number(screen, "Border thickness", t))
        {
            save_undo();
            border(canvas, t, r, g, b);
            set_msg("BORDER ADDED");
        }
        else
            set_msg("CANCELLED");
    }
    else if (id == B_FRAME)
    {
        int t;
        if (read_number(screen, "Frame thickness", t))
        {
            save_undo();
            if (frame(canvas, t, r, g, b))
            {
                if (canvas.W > MAX_VIS_W)
                    set_msg("FRAMED. RIGHT PART HIDDEN");
                else
                    set_msg("FRAME ADDED");
            }
            else
            {
                do_undo();
                set_msg("NO ROOM FOR A FRAME");
            }
        }
        else
            set_msg("CANCELLED");
    }
    else if (id == B_TINT)
    {
        int s;
        if (read_number(screen, "Tint strength 0-100", s))
        {
            save_undo();
            tint(canvas, r, g, b, s);
            set_msg("TINT APPLIED");
        }
        else
            set_msg("CANCELLED");
    }
    else if (id == B_GREY)
    {
        save_undo();
        grey(canvas);
        set_msg("TURNED GREY");
    }
    else if (id == B_RED)
    {
        save_undo();
        red(canvas);
        set_msg("RED CHANNEL ONLY");
    }
    else if (id == B_NEW)
    {
        int w, h;
        if (read_number(screen, "New width 100-800", w) && read_number(screen, "New height 100-1000", h))
        {
            if (w > MAX_VIS_W)
                w = MAX_VIS_W;
            save_undo();
            new_canvas(canvas, w, h, 255, 255, 255);
            set_msg("NEW CANVAS");
        }
        else
            set_msg("CANCELLED");
    }
    else if (id == B_UNDO)
    {
        if (do_undo())
            set_msg("UNDONE");
        else
            set_msg("NOTHING TO UNDO");
    }
    else if (id == B_QUIT)
    {
        close_display();
    }
}

static void panel_click(int mx, int my)
{
    int i = 0;
    while (i < B_COUNT)
    {
        int bx = btn_x(i);
        int by = btn_y(i);
        if (mx >= bx && mx < bx + 94 && my >= by && my < by + 26)
        {
            if (i <= B_CROP)
                select_tool(i);
            else
                do_action(i);
            return;
        }
        i++;
    }

    i = 0;
    while (i < 12)
    {
        int x = 4 + (i % 4) * 48;
        int y = 346 + (i / 4) * 28;
        if (mx >= x && mx < x + 44 && my >= y && my < y + 24)
        {
            colIdx = i;
            return;
        }
        i++;
    }

    if (mx >= 4 && mx < 196 && my >= 436 && my < 462)
    {
        int t;
        if (read_number(screen, "Thickness 1-50", t))
        {
            if (t < 1)
                t = 1;
            if (t > 50)
                t = 50;
            thick = t;
        }
        return;
    }
    if (mx >= 4 && mx < 196 && my >= 466 && my < 492)
    {
        fillOn = !fillOn;
        return;
    }
}

int main()
{
    new_canvas(canvas, 780, 600, 255, 255, 255);
    compose();

    bool painting = false;
    int prevX = 0, prevY = 0;

    while (display(screen, 60))
    {
        Position mp = get_mouse_pos();
        int cx = mp.x - PANEL_W;
        int cy = mp.y;
        bool inCanvas = (mp.x >= PANEL_W && cx < canvas.W && cx < MAX_VIS_W &&
                         cy >= 0 && cy < canvas.H);
        int r = PAL[colIdx][0];
        int g = PAL[colIdx][1];
        int b = PAL[colIdx][2];

        if (is_key_pressed(256))
        {
            clicks = 0;
            painting = false;
            set_msg("CANCELLED");
        }

        if (is_mouse_left_pressed() && mp.x < PANEL_W)
        {
            painting = false;
            panel_click(mp.x, mp.y);
        }
        else if (inCanvas)
        {
            if (tool == B_BRUSH)
            {
                if (is_mouse_left_pressed())
                {
                    save_undo();
                    painting = true;
                    prevX = cx;
                    prevY = cy;
                    line(canvas, cx, cy, cx, cy, thick, r, g, b);
                }
                else if (painting && is_mouse_left_down())
                {
                    line(canvas, prevX, prevY, cx, cy, thick, r, g, b);
                    prevX = cx;
                    prevY = cy;
                }
            }
            else if (is_mouse_left_pressed())
            {
                if (tool == B_TEXT)
                {
                    save_undo();
                    text(canvas, textStr, cx, cy, textSize, r, g, b);
                }
                else
                {
                    pts[clicks].x = cx;
                    pts[clicks].y = cy;
                    clicks++;

                    int needed = (tool == B_TRI) ? 3 : 2;
                    if (clicks == needed)
                    {
                        clicks = 0;
                        save_undo();

                        int dx = pts[1].x - pts[0].x;
                        int dy = pts[1].y - pts[0].y;
                        int radius = (int)sqrt((double)(dx * dx + dy * dy));

                        if (tool == B_LINE)
                            line(canvas, pts[0].x, pts[0].y, pts[1].x, pts[1].y, thick, r, g, b);
                        else if (tool == B_RECT)
                            rectangle(canvas, pts[0].x, pts[0].y, pts[1].x, pts[1].y, fillOn, thick, r, g, b);
                        else if (tool == B_TRI)
                            triangle(canvas, pts[0].x, pts[0].y, pts[1].x, pts[1].y,
                                     pts[2].x, pts[2].y, fillOn, thick, r, g, b);
                        else if (tool == B_CIRCLE)
                            circle(canvas, pts[0].x, pts[0].y, radius, fillOn, thick, r, g, b);
                        else if (tool == B_ARC)
                            arc(canvas, pts[0].x, pts[0].y, radius, arcStart, arcEnd, thick, r, g, b);
                        else if (tool == B_SHAPE)
                            shape(canvas, pts[0].x, pts[0].y, radius, sides, fillOn, thick, r, g, b);
                        else if (tool == B_CROP)
                        {
                            int oldW = canvas.W;
                            int oldH = canvas.H;
                            crop(canvas, pts[0].x, pts[0].y, pts[1].x, pts[1].y);
                            if (canvas.W == oldW && canvas.H == oldH)
                                set_msg("NOTHING CROPPED. MIN 100X100");
                            else
                            {
                                set_msg("CROPPED");
                                tool = B_BRUSH;
                            }
                        }
                    }
                }
            }
        }

        if (!inCanvas || !is_mouse_left_down())
            painting = false;

        compose();
    }

    return 0;
}

/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp picture.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/