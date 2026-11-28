#include <math.h>
__forceinline float Extremum(float start, float control, float end)
{
    float denominator = 2.0f * control - start - end;
    return denominator == 0.0f ? -1.0f : (control - start) / denominator;
}

struct Point
{
    short x, y;
};
struct Contour
{
    unsigned start, count;
};
void FUN_009444F0(float x0, float y0, float x1, float y1, float x2, float y2, float t, float *x, float *y);

struct GFxContourBounds
{
    char pad[0x2c];
    Point **points;
    char pad30[4];
    unsigned count;
    char pad38[8];
    Contour **contours;

    void FUN_009D7140(int *minx, int *miny, int *maxx, int *maxy);
};

// Calculates the bounds of the indexed quadratic contours.
// FUNCTION: 0x009D7140
void GFxContourBounds::FUN_009D7140(int *minx, int *miny, int *maxx, int *maxy)
{
    *minx = 0x3fff;
    *miny = 0x3fff;
    *maxx = -0x3fff;
    *maxy = -0x3fff;
    for (unsigned i = 0; i < count; ++i)
    {
        Contour *c = &contours[i >> 6][i & 63];
        Point p = points[c->start >> 6][c->start & 63];
        p.x >>= 1;
        int y = p.y;
        int x = p.x;
        if (x < *minx)
            *minx = x;
        if (y < *miny)
            *miny = y;
        if (x > *maxx)
            *maxx = x;
        if (y > *maxy)
            *maxy = y;
        for (unsigned j = 1; j < c->count; ++j)
        {
            unsigned idx = c->start + j;
            Point *q = &points[idx >> 6][idx & 63];
            if (q->x & 1)
            {
                idx = c->start + (++j);
                Point *r = &points[idx >> 6][idx & 63];
                int x2 = r->x >> 1;
                float t = Extremum((double)(float)x, (double)(float)(q->x >> 1), x2);
                float ox, oy;
                if (t > 0.0f && t < 1.0f)
                {
                    FUN_009444F0((float)x, (float)y, (float)(q->x >> 1), (float)q->y, (float)(r->x >> 1), (float)r->y,
                                 t, &ox, &oy);
                    int iy = (int)((float)floor(oy) + 0.5);
                    int ix = (int)((float)floor(ox) + 0.5);
                    if (ix < *minx)
                        *minx = ix;
                    if (iy < *miny)
                        *miny = iy;
                    if (ix > *maxx)
                        *maxx = ix;
                    if (iy > *maxy)
                        *maxy = iy;
                }
                int y2 = r->y;
                t = Extremum((double)(float)y, (double)(float)q->y, y2);
                if (t > 0.0f && t < 1.0f)
                {
                    FUN_009444F0((float)x, (float)y, (float)(q->x >> 1), (float)q->y, (float)(r->x >> 1), (float)r->y,
                                 t, &ox, &oy);
                    int iy = (int)((float)floor(oy) + 0.5);
                    int ix = (int)((float)floor(ox) + 0.5);
                    if (ix < *minx)
                        *minx = ix;
                    if (iy < *miny)
                        *miny = iy;
                    if (ix > *maxx)
                        *maxx = ix;
                    if (iy > *maxy)
                        *maxy = iy;
                }
                p = *r;
            }
            else
            {
                p = *q;
            }
            p.x >>= 1;
            y = p.y;
            x = p.x;
            if (x < *minx)
                *minx = x;
            if (y < *miny)
                *miny = y;
            if (x > *maxx)
                *maxx = x;
            if (y > *maxy)
                *maxy = y;
        }
    }
}
