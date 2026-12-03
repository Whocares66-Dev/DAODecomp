// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include <math.h>

void FUN_009F3A00();
void FUN_009F3430();

struct GFxEdgeAAProcessor
{
    char pad0[0x8c];
    char hasEdges;
    void Process(float a, int b);
};

static __forceinline float upper(float x, float hi)
{
    return x < hi ? x : hi;
}
static __forceinline float lower(float x, float lo)
{
    return x < lo ? lo : x;
}
static __forceinline float clamp(float x, float lo, float hi)
{
    return lower(upper(x, hi), lo);
}

// From src/ThirdParty_Scaleform/0x009EB020_FUN_009EB020.cpp
// FUNCTION: 0x009EB020
void GFxEdgeAAProcessor::Process(float a, int b)
{
    ((void(__thiscall *)(GFxEdgeAAProcessor *, float, int))FUN_009F3A00)(this, a, b);
    if (hasEdges)
        ((void(__thiscall *)(GFxEdgeAAProcessor *))FUN_009F3430)(this);
}

// Computes the clamped projection of a point onto a segment.
// From src/ThirdParty_Scaleform/0x009EB050_FUN_009EB050.cpp
// FUNCTION: 0x009EB050
float FUN_009EB050(short *p, short *a, short *b)
{
    float result = 0.5f;
    float dx = (float)(int)b[0] - (float)(int)a[0];
    float dy = (float)(int)b[1] - (float)(int)a[1];
    float len = dx * dx + dy * dy;
    if (fabs(len) > 0.0001)
    {
        float py = (float)(int)p[1] - (float)(int)a[1];
        float px = (float)(int)p[0] - (float)(int)a[0];
        float dot = py * dy + px * dx;
        float t = dot / len;
        result = clamp(t, 0.0f, 1.0f);
    }
    return result;
}
