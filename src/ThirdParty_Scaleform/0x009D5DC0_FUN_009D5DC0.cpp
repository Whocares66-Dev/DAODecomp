struct Point
{
    float x, y;
};

struct PathData
{
    char pad[0x14];
    Point **pages;
};

struct Path
{
    PathData *data;
    unsigned count, start;
    int left, right, unk14;

    __forceinline Point &at(unsigned j)
    {
        j += start;
        return data->pages[j >> 8][j & 255];
    }
};

struct Shape
{
    char pad[0x1c];
    unsigned count;
    char pad20[8];
    Path **pages;

    bool FUN_009D5DC0(float x, float y, bool winding);
};

// Tests whether the point is inside the filled paths using winding or parity.
// FUNCTION: 0x009D5DC0
bool Shape::FUN_009D5DC0(float x, float y, bool winding)
{
    int result = 0;
    unsigned i = 0;
    unsigned n = count;
    if (n > 0)
    {
        do
        {
            Path &p = pages[i >> 6][i & 63];
            int left = p.left, right = p.right;
            if (left != right && p.count > 1)
            {
                for (unsigned step = 1; step < p.count; ++step)
                {
                    Point a = p.at(step - 1);
                    Point b = p.at(step);
                    if (a.y != b.y)
                    {
                        int dir = 1;
                        if (b.y < a.y)
                        {
                            a = p.at(step);
                            b = p.at(step - 1);
                            dir = -1;
                        }
                        if (y >= a.y && y < b.y)
                        {
                            double cross = x;
                            cross -= b.x;
                            cross *= b.y - a.y;
                            cross -= (b.x - a.x) * (y - b.y);
                            if ((float)cross > 0.0f)
                            {
                                if (winding)
                                {
                                    if (left >= 0)
                                        result += (left + 1) * dir;
                                    if (right >= 0)
                                        result -= (right + 1) * dir;
                                }
                                else
                                {
                                    if (left >= 0)
                                        result ^= 1;
                                    if (right >= 0)
                                        result ^= 1;
                                }
                            }
                        }
                    }
                }
            }
        } while (++i < n);
    }
    return result != 0;
}
