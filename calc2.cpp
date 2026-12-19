#include "raylib.h"
#include <string>
using namespace std;

int main()
{
    InitWindow(340, 500, "My Calculator");
    SetTargetFPS(60);

    string display = "";
    string op = "";
    float firstNum = 0;

    const char *buttons[16] = {
        "7", "8", "9", "+",
        "4", "5", "6", "-",
        "1", "2", "3", "*",
        "0", "C", "=", "/"};

    while (!WindowShouldClose())
    {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            int mx = GetMouseX();
            int my = GetMouseY();

            for (int i = 0; i < 16; i++)
            {
                int x = 20 + (i % 4) * 75;
                int y = 120 + (i / 4) * 75;

                if (mx >= x && mx <= x + 65 && my >= y && my <= y + 60)
                {
                    string b = buttons[i];

                    if (b == "C")
                    {
                        display = "";
                        op = "";
                    }
                    else if (b == "=")
                    {
                        float secondNum = display == "" ? 0 : stof(display);
                        float result = 0;
                        if (op == "+")
                            result = firstNum + secondNum;
                        if (op == "-")
                            result = firstNum - secondNum;
                        if (op == "*")
                            result = firstNum * secondNum;
                        if (op == "/")
                            result = secondNum != 0 ? firstNum / secondNum : 0;
                        display = to_string(result);
                        while (!display.empty() && display.back() == '0')
                            display.pop_back();
                        if (!display.empty() && display.back() == '.')
                            display.pop_back();
                        op = "";
                    }
                    else if (b == "+" || b == "-" || b == "*" || b == "/")
                    {
                        firstNum = display == "" ? 0 : stof(display);
                        op = b;
                        display = "";
                    }
                    else
                    {
                        display += b;
                    }
                }
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawRectangle(20, 20, 300, 70, LIGHTGRAY);
        DrawRectangleLines(20, 20, 300, 70, DARKGRAY);
        DrawText(display.c_str(), 30, 40, 30, BLACK);

        for (int i = 0; i < 16; i++)
        {
            int x = 20 + (i % 4) * 75;
            int y = 120 + (i / 4) * 75;
            DrawRectangle(x, y, 65, 60, SKYBLUE);
            DrawText(buttons[i], x + 24, y + 18, 25, DARKBLUE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}