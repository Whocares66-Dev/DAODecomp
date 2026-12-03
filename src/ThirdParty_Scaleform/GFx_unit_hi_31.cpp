// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GMatrix2D.h"
#include "gfx/GMemory.h"

void FUN_009D42A0();

struct GFxScale9Transform
{
    char pad[0x38];
    GMatrix2D matrix;
    char pad50[4];
    float x0, y0, x3, y3;
    char pad64[4];
    float x1, y1, x2, y2;
};

static __forceinline void TransformScale9Point(GFxScale9Transform *p, float *x, float *y)
{
    ((void(__thiscall *)(GFxScale9Transform *, float *, float *))FUN_009D42A0)(p, x, y);
}

struct GFxScale9Rect
{
    float x, y, z, w;
    GFxScale9Rect()
    {
    }
    void SetRect(float a, float b, float width, float height)
    {
        x = a;
        y = b;
        z = a + width;
        w = b + height;
    }
    GFxScale9Rect(float a, float b, float c, float d) : x(a), y(b), z(c), w(d)
    {
    }
    GFxScale9Rect(const GFxScale9Rect &r) : x(r.x), y(r.y), z(r.z), w(r.w)
    {
    }
};

static __forceinline void apply(GMatrix2D *m, float *x, float *y)
{
    float a = *x, b = *y;
    *x = b * m->M_[0][1] + a * m->M_[0][0] + m->M_[0][2];
    *y = b * m->M_[1][1] + m->M_[1][0] * a + m->M_[1][2];
}
static __forceinline float minimum(const float &a, const float &b)
{
    return a < b ? a : b;
}
static __forceinline float maximum(const float &a, const float &b)
{
    return a > b ? a : b;
}
static __forceinline bool Intersects(const GFxScale9Rect &q, const GFxScale9Rect &c)
{
    return q.w >= c.y && c.w >= q.y && c.z >= q.x && q.z >= c.x;
}
static __forceinline float minimum2(const float &a, const float &b)
{
    return a > b ? b : a;
}
static __forceinline bool Clip(GFxScale9Rect &q, GFxScale9Rect c)
{
    if (!Intersects(q, c))
    {
        q.SetRect(0, 0, 0, 0);
        return false;
    }
    q.x = maximum(q.x, c.x);
    q.z = minimum(c.z, q.z);
    q.y = maximum(q.y, c.y);
    q.w = minimum2(q.w, c.w);
    return true;
}
static __forceinline float Scale(float *x, float *y, float f)
{
    *x *= f;
    *y *= f;
    return f;
}

struct GFxScale9Quad
{
    float x, y, z, w, u, v, s, t;
    volatile int color;
};

struct GFxScale9GridBuilder
{
    float scale;
    GFxScale9Quad entries[9];
    int count;
    int value;

    // Builds transformed and clipped rectangles.
    // From src/ThirdParty_Scaleform/0x009D5230_FUN_009D5230.cpp
    // FUNCTION: 0x009D5230
    void Compute(GFxScale9Transform *p, GFxScale9Rect *clip, float factor, int v);
};

void GFxScale9GridBuilder::Compute(GFxScale9Transform *p, GFxScale9Rect *clip, float factor, int v)
{
    value = v;
    scale = 1.0f / factor;
    GFxScale9Rect r[9] = {GFxScale9Rect(p->x0, p->y0, p->x1, p->y1), GFxScale9Rect(p->x1, p->y0, p->x2, p->y1),
                          GFxScale9Rect(p->x2, p->y0, p->x3, p->y1), GFxScale9Rect(p->x0, p->y1, p->x1, p->y2),
                          GFxScale9Rect(p->x1, p->y1, p->x2, p->y2), GFxScale9Rect(p->x2, p->y1, p->x3, p->y2),
                          GFxScale9Rect(p->x0, p->y2, p->x1, p->y3), GFxScale9Rect(p->x1, p->y2, p->x2, p->y3),
                          GFxScale9Rect(p->x2, p->y2, p->x3, p->y3)};
    count = 0;
    float x = clip->x, y = clip->y, sx = 1.0f / float(clip->z - clip->x), sy = 1.0f / float(clip->w - clip->y);
    GMatrix2D m;
    m.SetInverse(p->matrix);
    for (int i = 0; i < 9; i++)
    {
        GFxScale9Rect &q = r[i];
        apply(&m, &q.x, &q.y);
        apply(&m, &q.z, &q.w);
        Clip(q, GFxScale9Rect(*clip));
        if (!(q.x >= q.z) && !(q.y >= q.w))
        {
            GFxScale9Quad &e = entries[count];
            e.x = q.x;
            e.y = q.y;
            e.z = q.z;
            e.w = q.w;
            TransformScale9Point(p, &e.x, &e.y);
            TransformScale9Point(p, &e.z, &e.w);
            float f = Scale(&e.x, &e.y, factor);
            Scale(&e.z, &e.w, f);
            e.u = sx * (q.x - x);
            e.v = sy * (q.y - y);
            e.s = (q.z - x) * sx;
            e.t = (q.w - y) * sy;
            e.color = -1;
            count++;
        }
    }
}
