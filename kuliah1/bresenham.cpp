#include <bits/stdc++.h>
using namespace std;

#define ROUND(a) ((int)(a + 0.5))

void lineBres(int xAwal, int xAkhir, int yAwal, int yAkhir)
{
    int deltaX = abs(xAkhir - xAwal), deltaY = abs(yAkhir - yAwal);
    int p = 2 * deltaY - deltaX;
    int twoDeltaY = 2 * deltaY, twoDeltaX = 2 * deltaX;
    int x, y, xEnd;

    if (xAwal > xAkhir)
    {
        x = xAkhir;
        y = yAkhir;
        xEnd = xAwal;
    }
    else
    {
        x = xAwal;
        y = yAwal;
        xEnd = xAkhir;
    }

    // setPixel(x, y);

    while (x < xEnd)
    {
        x++;
        if (p < 0)
        {
            p += twoDeltaY;
        }
        else
        {
            y++;
            p += twoDeltaX;
        }

        // setPixel(x, y);
    }
}