#pragma once

struct Point2i
{
    Point2i() : x(0), y(0)
    {
    }
    Point2i(int px, int py) : x(px), y(py)
    {
    }
    int x;
    int y;
    static Point2i s_invalid;
};
