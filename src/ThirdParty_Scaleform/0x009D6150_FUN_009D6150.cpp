#include <math.h>

struct Point
{
    float x;
    float y;
};

struct ArrayData
{
    unsigned count;
    unsigned pageCount;
    unsigned pageCapacity;
    Point **pages;
    unsigned growth;

    void FUN_00947070(unsigned page);
};

struct State
{
    int unk0;
    unsigned count;
};

struct Curve
{
    int unk0;
    float tolerance;
    ArrayData points;
    int pad1C[5];
    State *state;

    __forceinline void AppendEndpoint(float x, float y)
    {
        Point end = {x, y};
        ArrayData *array = &points;
        unsigned page = array->count >> 8;
        if (page >= array->pageCount)
            array->FUN_00947070(page);
        array->pages[page][array->count & 255] = end;
        ++array->count;
        ++state->count;
    }

    void FUN_009D6150(float x1, float y1, float x2, float y2, float x3, float y3);
};

// Subdivides a quadratic Bezier until each segment is flat enough to append its
// endpoint.
// FUNCTION: 0x009D6150
void Curve::FUN_009D6150(float x1, float y1, float x2, float y2, float x3, float y3)
{
    float x12 = (x2 + x1) * 0.5, y12 = (y2 + y1) * 0.5;
    float x23 = (x3 + x2) * 0.5, y23 = (y3 + y2) * 0.5;
    float dx = x3 - x1, dy = y3 - y1;
    float cross = dy * (x2 - x3) - dx * (y2 - y3);
    cross = (float)fabs(cross);
    if (cross > 9.999999747378752e-05)
    {
        if (cross * cross <= tolerance * (dx * dx + dy * dy))
        {
            AppendEndpoint(x3, y3);
            return;
        }

        float x123 = (x12 + x23) * 0.5, y123 = (y12 + y23) * 0.5;
        FUN_009D6150(x1, y1, x12, y12, x123, y123);
        FUN_009D6150(x123, y123, x23, y23, x3, y3);
        return;
    }
    AppendEndpoint(x3, y3);
}
