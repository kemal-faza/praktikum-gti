#include <bits/stdc++.h>
using namespace std;

#define ROUND(a) ((int)(a + 0.5))

void lineDDA(int xAwal, int xAkhir, int yAwal, int yAkhir)
{
    int deltaX = xAkhir - xAwal, deltaY = yAkhir - yAwal, steps, k;
    float xIncrement, yIncrement, x = xAwal, y = yAwal;

    steps = abs(deltaX) > abs(deltaY) ? abs(deltaX) : abs(deltaY);

    xIncrement = deltaX / (float)steps;
    yIncrement = deltaY / (float)steps;

    // setPixel(ROUND(x), ROUND(y));

    for (k = 0; k < steps; k++)
    {
        x += xIncrement;
        y += yIncrement;
        // setPixel(ROUND(x), ROUND(y));
    }
}