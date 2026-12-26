// bscs26064
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.

int main()
{
    new_canvas(img, 800, 600, 255, 255, 255);
    bool cropping = false;
    Position cropStart = {-1, -1};
    bool placingText = false;
    char pendingText[200];
    int textSize = 3, textR = 0, textG = 0, textB = 0;
    bool placingShape = false;
    Position shapeCentre = {-1, -1};
    int shapeSides = 5, shapeFilled = 1, shapeThick = 3;
    int shapeR = 0, shapeG = 0, shapeB = 0;
    bool placingRect = false;
    Position rectStart = {-1, -1};
    int rectFilled = 0, rectThick = 3;
    int rectR = 0, rectG = 0, rectB = 0;
    bool placingCircle = false;
    Position circleCentre = {-1, -1};
    int circleFilled = 0, circleThick = 3;
    int circleR = 0, circleG = 0, circleB = 0;
    bool placingTri = false;
    Position triPts[3] = {{0, 0}, {0, 0}, {0, 0}};
    int triCount = 0;
    int triFilled = 0, triThick = 3;
    int triR = 0, triG = 0, triB = 0;
    bool placingArc = false;
    Position arcCentre = {-1, -1};
    int arcStart = 0, arcEnd = 180, arcThick = 3;
    int arcR = 0, arcG = 0, arcB = 0;
    bool placingLine = false;
    Position lineStart = {-1, -1};
    int lineThick = 3;
    int lineR = 0, lineG = 0, lineB = 0;

    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";

    while (display(img, 60))
    {
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q'))
        {
            close_display(); // display() returns false next time, so the loop ends
        }

        if (is_key_pressed('T'))
        {
            cout << "Text settings: size red green blue (e.g. 3 0 0 0): ";
            cin >> textSize >> textR >> textG >> textB;
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Please type four numbers.\n";
            }
            else
            {
                cin.ignore(1000, '\n');
                cout << "Type your text: ";
                cin.getline(pendingText, 200);
                placingText = true;
                cout << "Click where the text should start (Esc cancels)\n";
            }
        }

        if (is_key_pressed('N'))
        {
            cout << "Triangle: filled(1/0) thickness red green blue (e.g. 0 3 0 160 0): ";
            cin >> triFilled >> triThick >> triR >> triG >> triB;
            if (cin.fail())
            {
                cin.clear();
                cout << "Please type five numbers.\n";
            }
            else
            {
                placingTri = true;
                triCount = 0;
                cout << "Click the three corners (Esc cancels)\n";
            }
            cin.ignore(1000, '\n');
        }

        if (is_key_pressed('G'))
        {
            grey(img);
            cout << "Image turned grey\n";
        }

        if (is_key_pressed('I'))
        {
            int r, g, b, strength;
            cout << "Tint: red green blue strength(0-100) (e.g. 255 0 0 30): ";
            cin >> r >> g >> b >> strength;
            if (cin.fail())
            {
                cin.clear();
                cout << "Please type four numbers.\n";
            }
            else
            {
                tint(img, r, g, b, strength);
                cout << "Tint applied\n";
            }
            cin.ignore(1000, '\n');
        }

        if (is_key_pressed('L'))
        {
            cout << "Line: thickness red green blue (e.g. 3 255 0 0): ";
            cin >> lineThick >> lineR >> lineG >> lineB;
            if (cin.fail())
            {
                cin.clear();
                cout << "Please type four numbers.\n";
            }
            else
            {
                placingLine = true;
                lineStart.x = -1;
                cout << "Click the start point, then the end point (Esc cancels)\n";
            }
            cin.ignore(1000, '\n');
        }

        if (placingLine && is_key_pressed(256))
        {
            placingLine = false;
            cout << "Line cancelled\n";
        }

        if (placingLine && is_mouse_left_pressed())
        {
            Position p = get_mouse_pos();
            if (p.x >= 0 && p.x < img.W && p.y >= 0 && p.y < img.H)
            {
                if (lineStart.x == -1)
                {
                    lineStart = p;
                }
                else
                {
                    line(img, lineStart.x, lineStart.y, p.x, p.y,
                         lineThick, lineR, lineG, lineB);
                    placingLine = false;
                }
            }
        }

        if (is_key_pressed('A'))
        {
            cout << "Arc: startAngle endAngle thickness red green blue (e.g. 0 180 3 255 0 0): ";
            cin >> arcStart >> arcEnd >> arcThick >> arcR >> arcG >> arcB;
            if (cin.fail())
            {
                cin.clear();
                cout << "Please type six numbers.\n";
            }
            else
            {
                placingArc = true;
                arcCentre.x = -1;
                cout << "Click the centre, then click any point for the radius (Esc cancels)\n";
            }
            cin.ignore(1000, '\n');
        }

        if (placingArc && is_key_pressed(256))
        {
            placingArc = false;
            cout << "Arc cancelled\n";
        }

        if (placingArc && is_mouse_left_pressed())
        {
            Position p = get_mouse_pos();
            if (p.x >= 0 && p.x < img.W && p.y >= 0 && p.y < img.H)
            {
                if (arcCentre.x == -1)
                {
                    arcCentre = p;
                }
                else
                {
                    double dx = p.x - arcCentre.x;
                    double dy = p.y - arcCentre.y;
                    int radius = (int)sqrt(dx * dx + dy * dy);
                    arc(img, arcCentre.x, arcCentre.y, radius,
                        arcStart, arcEnd, arcThick, arcR, arcG, arcB);
                    placingArc = false;
                }
            }
        }

        if (is_key_pressed('E'))
        {
            red(img);
            cout << "Red channel only\n";
        }

        if (placingTri && is_key_pressed(256))
        {
            placingTri = false;
            cout << "Triangle cancelled\n";
        }

        if (placingTri && is_mouse_left_pressed())
        {
            Position p = get_mouse_pos();
            if (p.x >= 0 && p.x < img.W && p.y >= 0 && p.y < img.H)
            {
                triPts[triCount] = p;
                triCount++;
                if (triCount == 3)
                {
                    triangle(img, triPts[0].x, triPts[0].y, triPts[1].x, triPts[1].y,
                             triPts[2].x, triPts[2].y, triFilled == 1, triThick,
                             triR, triG, triB);
                    placingTri = false;
                }
            }
        }

        if (is_key_pressed('K'))
        {
            cout << "Circle: filled(1/0) thickness red green blue (e.g. 0 3 0 0 255): ";
            cin >> circleFilled >> circleThick >> circleR >> circleG >> circleB;
            if (cin.fail())
            {
                cin.clear();
                cout << "Please type five numbers.\n";
            }
            else
            {
                placingCircle = true;
                circleCentre.x = -1;
                cout << "Click the centre, then click any point on the edge (Esc cancels)\n";
            }
            cin.ignore(1000, '\n');
        }

        if (placingCircle && is_key_pressed(256))
        {
            placingCircle = false;
            cout << "Circle cancelled\n";
        }

        if (placingCircle && is_mouse_left_pressed())
        {
            Position p = get_mouse_pos();
            if (p.x >= 0 && p.x < img.W && p.y >= 0 && p.y < img.H)
            {
                if (circleCentre.x == -1)
                {
                    circleCentre = p;
                }
                else
                {
                    double dx = p.x - circleCentre.x;
                    double dy = p.y - circleCentre.y;
                    int radius = (int)sqrt(dx * dx + dy * dy);
                    circle(img, circleCentre.x, circleCentre.y, radius,
                           circleFilled == 1, circleThick, circleR, circleG, circleB);
                    placingCircle = false;
                }
            }
        }

        if (is_key_pressed('R'))
        {
            cout << "Rectangle: filled(1/0) thickness red green blue (e.g. 0 3 255 0 0): ";
            cin >> rectFilled >> rectThick >> rectR >> rectG >> rectB;
            if (cin.fail())
            {
                cin.clear();
                cout << "Please type five numbers.\n";
            }
            else
            {
                placingRect = true;
                rectStart.x = -1;
                cout << "Click the first corner, then the opposite corner (Esc cancels)\n";
            }
            cin.ignore(1000, '\n');
        }

        if (placingRect && is_key_pressed(256))
        {
            placingRect = false;
            cout << "Rectangle cancelled\n";
        }

        if (placingRect && is_mouse_left_pressed())
        {
            Position p = get_mouse_pos();
            if (p.x >= 0 && p.x < img.W && p.y >= 0 && p.y < img.H)
            {
                if (rectStart.x == -1)
                {
                    rectStart = p;
                }
                else
                {
                    rectangle(img, rectStart.x, rectStart.y, p.x, p.y,
                              rectFilled == 1, rectThick, rectR, rectG, rectB);
                    placingRect = false;
                }
            }
        }

        if (is_key_pressed('P'))
        {
            cout << "Shape: sides filled(1/0) thickness red green blue (e.g. 6 1 3 255 0 0): ";
            cin >> shapeSides >> shapeFilled >> shapeThick >> shapeR >> shapeG >> shapeB;
            if (cin.fail())
            {
                cin.clear();
                cout << "Please type six numbers.\n";
            }
            else
            {
                placingShape = true;
                shapeCentre.x = -1;
                cout << "Click the centre, then click where a corner should be (Esc cancels)\n";
            }
            cin.ignore(1000, '\n');
        }

        if (placingShape && is_key_pressed(256))
        {
            placingShape = false;
            cout << "Shape cancelled\n";
        }

        if (placingShape && is_mouse_left_pressed())
        {
            Position p = get_mouse_pos();
            if (p.x >= 0 && p.x < img.W && p.y >= 0 && p.y < img.H)
            {
                if (shapeCentre.x == -1)
                {
                    shapeCentre = p;
                }
                else
                {
                    double dx = p.x - shapeCentre.x;
                    double dy = p.y - shapeCentre.y;
                    int radius = (int)sqrt(dx * dx + dy * dy);
                    shape(img, shapeCentre.x, shapeCentre.y, radius,
                          shapeSides, shapeFilled == 1, shapeThick,
                          shapeR, shapeG, shapeB);
                    placingShape = false;
                }
            }
        }

        if (placingText && is_key_pressed(256))
        {
            placingText = false;
            cout << "Text cancelled\n";
        }

        if (placingText && is_mouse_left_pressed())
        {
            Position p = get_mouse_pos();
            text(img, pendingText, p.x, p.y, textSize, textR, textG, textB);
            placingText = false;
        }

        if (is_key_pressed('M'))
        {
            mirror(img, true);
            cout << "Mirrored left-right\n";
        }

        if (is_key_pressed('V'))
        {
            mirror(img, false);
            cout << "Flipped top-bottom\n";
        }

        if (is_key_pressed('O'))
        {
            char name[200];
            cout << "Enter BMP file name (e.g. photo.bmp): ";
            cin.getline(name, 200);
            if (load_bmp(img, name))
            {
                cout << "Loaded " << name << " (" << img.W << "x" << img.H << ")\n";
            }
            else
            {
                cout << "Could not load " << name << " (needs a 24-bit BMP, max 1000x1000)\n";
            }
        }

        if (is_key_pressed('S'))
        {
            int w, h;
            cout << "Stretch to (width height), e.g. 400 300: ";
            cin >> w >> h;
            cin.ignore(1000, '\n');
            stretch(img, w, h);
            cout << "Image is now " << img.W << "x" << img.H << "\n";
        }

        if (is_key_pressed('C'))
        {
            int percent;
            cout << "Scale by percent (50 = half, 200 = double): ";
            cin >> percent;
            cin.ignore(1000, '\n');
            scale(img, percent);
            cout << "Image is now " << img.W << "x" << img.H << "\n";
        }

        if (is_key_pressed('B'))
        {
            int t, r, g, b;
            cout << "Border: thickness red green blue (e.g. 10 255 0 0): ";
            cin >> t >> r >> g >> b;
            if (cin.fail())
            {
                cin.clear();
                cout << "Please type four numbers.\n";
            }
            else
            {
                border(img, t, r, g, b);
                cout << "Border added\n";
            }
            cin.ignore(1000, '\n');
        }

        if (is_key_pressed('F'))
        {
            int t, r, g, b;
            cout << "Frame: thickness red green blue (e.g. 30 139 69 19): ";
            cin >> t >> r >> g >> b;
            if (cin.fail())
            {
                cin.clear();
                cout << "Please type four numbers.\n";
            }
            else if (frame(img, t, r, g, b))
            {
                cout << "Image is now " << img.W << "x" << img.H << "\n";
            }
            else
            {
                cout << "No room for a frame (max 1000x1000)\n";
            }
            cin.ignore(1000, '\n');
        }

        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed())
        {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                 << " after " << get_time() << " seconds\n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down() && !cropping && !placingText && !placingShape && !placingRect && !placingCircle && !placingTri && !placingArc && !placingLine)
        {
            Position pos = get_mouse_pos();

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -2;
            while (dy <= 2)
            {
                int dx = -2;
                while (dx <= 2)
                {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H)
                    {
                        img.pic[py][px][0] = 255;
                        img.pic[py][px][1] = 255;
                        img.pic[py][px][2] = 0;
                    }
                    dx++;
                }
                dy++;
            }
        }

        if (is_key_pressed('X'))
        {
            cropping = true;
            cropStart.x = -1;
            cout << "Crop: click the first corner, then the opposite corner (Esc cancels)\n";
        }

        if (cropping && is_key_pressed(256))
        {
            cropping = false;
            cout << "Crop cancelled\n";
        }

        if (cropping && is_mouse_left_pressed())
        {
            Position p = get_mouse_pos();
            if (p.x >= 0 && p.x < img.W && p.y >= 0 && p.y < img.H)
            {
                if (cropStart.x == -1)
                {
                    cropStart = p;
                    cout << "First corner set at " << p.x << ", " << p.y << "\n";
                }
                else
                {
                    crop(img, cropStart.x, cropStart.y, p.x, p.y);
                    cout << "Image is now " << img.W << "x" << img.H << "\n";
                    cropping = false;
                }
            }
        }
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