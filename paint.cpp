// Roll number: bscs26064
#include "picture.h"
#include "helper.h"
#include "bonus.h"
#include <cmath>
#include <cstring>

Picture canvas;
Picture screen;

const int UNDO_MAX = 10;
Picture undoBuf[UNDO_MAX];
int undoCount = 0;
int undoTop = 0;

const int PANEL_W = 240;
const int PANEL_H = 740;
const int MAX_VIS_W = 760;

const int BTN_W = 110;
const int BTN_H = 28;
const int SW_W = 52;
const int SW_H = 22;

const int PAL_Y = 452;
const int SLIDER_Y = 546;
const int SWATCH_Y = 612;
const int OPT_Y = 640;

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
    B_FILL,
    B_PICK,
    B_OPEN,
    B_SAVE,
    B_STRETCH,
    B_SCALE,
    B_PIXEL,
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
    "BRUSH", "LINE", "RECT", "CIRCLE", "TRI", "ARC", "SHAPE", "TEXT", "CROP", "BUCKET", "PICK",
    "OPEN", "SAVE", "STRETCH", "SCALE", "PIXEL", "MIRROR", "FLIP", "BORDER", "FRAME",
    "TINT", "GREY", "RED", "NEW", "UNDO", "QUIT"};

const char *HINTS[11] = {
    "DRAG TO PAINT", "CLICK START AND END", "CLICK TWO CORNERS",
    "CLICK CENTRE THEN EDGE", "CLICK THREE CORNERS", "CLICK CENTRE THEN EDGE",
    "CLICK CENTRE THEN CORNER", "CLICK WHERE TEXT STARTS", "CLICK TWO CORNERS",
    "CLICK AN AREA TO FILL", "CLICK TO PICK A COLOUR"};

const int PAL[12][3] = {
    {0, 0, 0}, {255, 255, 255}, {128, 128, 128}, {220, 0, 0}, {0, 160, 0}, {0, 0, 255}, {255, 230, 0}, {255, 140, 0}, {128, 0, 128}, {0, 200, 220}, {139, 69, 19}, {255, 105, 180}};

int tool = B_BRUSH;
int colIdx = 0;
int curCol[3] = {0, 0, 0};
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
    Picture &s = undoBuf[undoTop];
    s.W = canvas.W;
    s.H = canvas.H;
    int y = 0;
    while (y < canvas.H)
    {
        memcpy(s.pic[y], canvas.pic[y], canvas.W * 3);
        y++;
    }
    undoTop = (undoTop + 1) % UNDO_MAX;
    if (undoCount < UNDO_MAX)
        undoCount++;
}

static bool do_undo()
{
    if (undoCount == 0)
        return false;
    undoTop = (undoTop + UNDO_MAX - 1) % UNDO_MAX;
    Picture &s = undoBuf[undoTop];
    canvas.W = s.W;
    canvas.H = s.H;
    int y = 0;
    while (y < canvas.H)
    {
        memcpy(canvas.pic[y], s.pic[y], canvas.W * 3);
        y++;
    }
    undoCount--;
    return true;
}

static void discard_undo()
{
    if (undoCount == 0)
        return;
    undoTop = (undoTop + UNDO_MAX - 1) % UNDO_MAX;
    undoCount--;
}

static void fit_width()
{
    if (canvas.W > MAX_VIS_W)
        scale(canvas, MAX_VIS_W * 100 / canvas.W);
}

static int btn_x(int i) { return 8 + (i % 2) * 114; }
static int btn_y(int i) { return 10 + (i / 2) * 32; }

static void divider(int y)
{
    rectangle(screen, 8, y, PANEL_W - 9, y, true, 1, 180, 180, 180);
}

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
        draw_button(btn_x(i), btn_y(i), BTN_W, BTN_H, LABELS[i], i == tool);
        i++;
    }

    divider(432);
    text(screen, "COLOUR", 8, 438, 1, 90, 90, 90);

    i = 0;
    while (i < 12)
    {
        int x = 8 + (i % 4) * 56;
        int y = PAL_Y + (i / 4) * 28;
        rectangle(screen, x, y, x + SW_W - 1, y + SW_H - 1, true, 1, PAL[i][0], PAL[i][1], PAL[i][2]);
        if (i == colIdx)
            rectangle(screen, x, y, x + SW_W - 1, y + SW_H - 1, false, 3, 0, 0, 0);
        else
            rectangle(screen, x, y, x + SW_W - 1, y + SW_H - 1, false, 1, 100, 100, 100);
        i++;
    }

    draw_sliders(screen, SLIDER_Y, curCol);
    rectangle(screen, 8, SWATCH_Y, PANEL_W - 9, SWATCH_Y + 11, true, 1, curCol[0], curCol[1], curCol[2]);
    rectangle(screen, 8, SWATCH_Y, PANEL_W - 9, SWATCH_Y + 11, false, 1, 60, 60, 60);

    divider(632);

    char tb[24];
    join_number(tb, "THICK ", thick);
    draw_button(8, OPT_Y, BTN_W, BTN_H, tb, false);
    draw_button(122, OPT_Y, BTN_W, BTN_H, fillOn ? "FILL ON" : "FILL OFF", fillOn);

    divider(678);

    text(screen, "TOOL:", 8, 688, 1, 60, 60, 60);
    text(screen, LABELS[tool], 44, 688, 1, 0, 0, 0);
    text(screen, HINTS[tool], 8, 704, 1, 60, 60, 60);
    text(screen, statusMsg, 8, 720, 1, 170, 0, 0);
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
        int a = arcStart;
        int b = arcEnd;
        if (!(read_number(screen, "Arc start angle", a, true) && read_number(screen, "Arc end angle", b, true)))
        {
            set_msg("CANCELLED");
            return;
        }
        arcStart = a;
        arcEnd = b;
    }
    else if (id == B_SHAPE)
    {
        int s = sides;
        if (!read_number(screen, "Number of sides 3-20", s, true))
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
        int sz = textSize;
        if (!(read_text(screen, "Type your text", t, 100) && read_number(screen, "Text size 1-10", sz, true)))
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
    int r = curCol[0];
    int g = curCol[1];
    int b = curCol[2];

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
            {
                fit_width();
                set_msg("LOADED AND SHRUNK TO FIT");
            }
            else
                set_msg("IMAGE LOADED");
        }
        else
        {
            discard_undo();
            set_msg("COULD NOT OPEN FILE");
        }
    }
    else if (id == B_SAVE)
    {
        char name[100];
        if (!read_text(screen, "Save as, e.g. mypic.bmp", name, 100))
        {
            set_msg("CANCELLED");
            return;
        }
        int n = len_of(name);
        bool hasExt = n >= 4 && name[n - 4] == '.' &&
                      (name[n - 3] == 'b' || name[n - 3] == 'B') &&
                      (name[n - 2] == 'm' || name[n - 2] == 'M') &&
                      (name[n - 1] == 'p' || name[n - 1] == 'P');
        if (!hasExt && n <= 94)
        {
            name[n] = '.';
            name[n + 1] = 'b';
            name[n + 2] = 'm';
            name[n + 3] = 'p';
            name[n + 4] = '\0';
        }
        if (save_bmp(canvas, name))
            set_msg("SAVED");
        else
            set_msg("COULD NOT SAVE");
    }
    else if (id == B_PIXEL)
    {
        int n = 10;
        if (read_number(screen, "Pixel block size 2-100", n, true))
        {
            save_undo();
            pixelate(canvas, n);
            set_msg("PIXELATED");
        }
        else
            set_msg("CANCELLED");
    }
    else if (id == B_STRETCH)
    {
        int w = canvas.W > MAX_VIS_W ? MAX_VIS_W : canvas.W;
        int h = canvas.H;
        if (read_number(screen, "New width 100-760", w, true) && read_number(screen, "New height 100-1000", h, true))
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
        int p = 100;
        if (read_number(screen, "Scale percent, 50 = half", p, true))
        {
            int maxP = MAX_VIS_W * 100 / canvas.W;
            bool limited = p > maxP;
            if (limited)
                p = maxP;
            save_undo();
            scale(canvas, p);
            if (limited)
                set_msg("SCALED. LIMITED TO FIT WINDOW");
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
        int t = 10;
        if (read_number(screen, "Border thickness", t, true))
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
        int t = 20;
        if (read_number(screen, "Frame thickness 1-200", t, true))
        {
            if (t < 1)
                t = 1;
            if (t > 200)
                t = 200;
            save_undo();
            bool shrunk = false;
            if (canvas.W + 2 * t > MAX_VIS_W)
            {
                scale(canvas, (MAX_VIS_W - 2 * t) * 100 / canvas.W);
                shrunk = true;
            }
            if (frame(canvas, t, r, g, b))
            {
                if (shrunk)
                    set_msg("FRAMED. IMAGE SHRUNK TO FIT");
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
        int s = 30;
        if (read_number(screen, "Tint strength 0-100", s, true))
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
        int w = canvas.W > MAX_VIS_W ? MAX_VIS_W : canvas.W;
        int h = canvas.H;
        if (read_number(screen, "New width 100-760", w, true) && read_number(screen, "New height 100-1000", h, true))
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
        if (mx >= bx && mx < bx + BTN_W && my >= by && my < by + BTN_H)
        {
            if (i <= B_PICK)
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
        int x = 8 + (i % 4) * 56;
        int y = PAL_Y + (i / 4) * 28;
        if (mx >= x && mx < x + SW_W && my >= y && my < y + SW_H)
        {
            colIdx = i;
            curCol[0] = PAL[i][0];
            curCol[1] = PAL[i][1];
            curCol[2] = PAL[i][2];
            return;
        }
        i++;
    }

    if (mx >= 8 && mx < 8 + BTN_W && my >= OPT_Y && my < OPT_Y + BTN_H)
    {
        int t = thick;
        if (read_number(screen, "Thickness 1-50", t, true))
        {
            if (t < 1)
                t = 1;
            if (t > 50)
                t = 50;
            thick = t;
        }
        return;
    }
    if (mx >= 122 && mx < 122 + BTN_W && my >= OPT_Y && my < OPT_Y + BTN_H)
    {
        fillOn = !fillOn;
        return;
    }
}

int main()
{
    new_canvas(canvas, 760, 600, 255, 255, 255);
    compose();

    bool painting = false;
    int prevX = 0, prevY = 0;
    int dragCh = -1;

    while (display(screen, 60))
    {
        Position mp = get_mouse_pos();
        int cx = mp.x - PANEL_W;
        int cy = mp.y;
        bool inCanvas = (mp.x >= PANEL_W && cx < canvas.W && cx < MAX_VIS_W &&
                         cy >= 0 && cy < canvas.H);
        int r = curCol[0];
        int g = curCol[1];
        int b = curCol[2];

        if (is_key_pressed(256))
        {
            clicks = 0;
            painting = false;
            set_msg("CANCELLED");
        }

        if (is_mouse_left_pressed() && mp.x < PANEL_W)
        {
            painting = false;
            int ch = slider_channel(mp.x, mp.y, SLIDER_Y);
            if (ch >= 0)
                dragCh = ch;
            else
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
                else if (tool == B_FILL)
                {
                    save_undo();
                    flood_fill(canvas, cx, cy, r, g, b, 16);
                    set_msg("FILLED");
                }
                else if (tool == B_PICK)
                {
                    get_pixel_colour(canvas, cx, cy, curCol[0], curCol[1], curCol[2]);
                    colIdx = -1;
                    tool = B_BRUSH;
                    set_msg("COLOUR PICKED");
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
                            {
                                discard_undo();
                                set_msg("NOTHING CROPPED. MIN 100X100");
                            }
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

        if (dragCh >= 0)
        {
            if (is_mouse_left_down())
            {
                curCol[dragCh] = slider_value(mp.x);
                colIdx = -1;
            }
            else
                dragCh = -1;
        }

        if (!inCanvas || !is_mouse_left_down())
            painting = false;

        compose();
    }

    return 0;
}

/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp picture.cpp bonus.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp picture.cpp bonus.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp picture.cpp bonus.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/