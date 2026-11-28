struct Rect
{
    int l, t, r, b;
    int ContainsPointWithMargin(int *point, int marginX, int marginY);
};

// FUNCTION: 0x0070A9B0
int Rect::ContainsPointWithMargin(int *point, int marginX, int marginY)
{
    if (point[0] >= l + marginX && point[0] < r - marginX + l)
    {
        if (point[1] >= t + marginY && point[1] < b - marginY + t)
        {
            return 1;
        }
    }
    return 0;
}
