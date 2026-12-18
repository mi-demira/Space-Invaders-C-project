#include "graphics.h"
#include <iostream>

HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);


void draw_char(char ch, int x, int y, COLORS foreground_color, COLORS background_color)
{
    COORD pos = { static_cast<SHORT>(x), static_cast<SHORT>(y) };

    //Compute color attribute
    WORD colorAttr = static_cast<WORD>(foreground_color | (background_color << 4));

    //Write the character
    DWORD writtenChar;
    WriteConsoleOutputCharacterA(hConsoleOutput, &ch, 1, pos, &writtenChar);

    //Write the color attribute
    DWORD writtenAttr;
    WriteConsoleOutputAttribute(hConsoleOutput, &colorAttr, 1, pos, &writtenAttr);
}
