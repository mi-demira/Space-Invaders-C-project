#pragma once
#include <windows.h>

// Moves the cursor to (x, y) in the console
inline void goToXY(int x, int y) 
{
    COORD pos = { static_cast<SHORT>(x), static_cast<SHORT>(y) };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

