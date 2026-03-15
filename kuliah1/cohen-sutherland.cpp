#include <bits/stdc++.h>
using namespace std;

double hitungXP1(double x1, double ymax, double y1, double m)
{
    return x1 + (ymax - y1) / m;
};

double hitungXP2(double x1, double ymin, double y1, double m)
{
    return x1 + (ymin - y1) / m;
}

double hitungYP1(double y1, double xmax, double x1, double m)
{
    return y1 + m * (xmax - x1);
}

double hitungYP2(double y1, double xmin, double x1, double m)
{
    return y1 + m * (xmin - x1);
}

double hitungM(double x1, double y1, double x2, double y2)
{
    return (y2 - y1) / (x2 - x1);
}

void printTitik(double x, double y)
{
    cout << "(" << x << ";" << y << ")";
}

// void getTitikPotong(double x, double y, double xmin, double ymin, double xmax, double ymax)
// {
//     if (x < xmin )
// }

int main()
{
    double xmin = 1, ymin = 1, xmax = 4, ymax = 5;
    double x1, y1, x2, y2;

    cin >> x1 >> y1 >> x2 >> y2;

    double m = hitungM(x1, y1, x2, y2);

    // cout << m;
    // printTitik(hitungXP2(x1, ymin, y1, m), ymin);
    printTitik(hitungYP2(y1, xmin, x1, m), xmin);

    return 0;
}