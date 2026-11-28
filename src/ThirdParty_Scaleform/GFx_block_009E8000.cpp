#include <math.h>

struct Obj
{
    char pad0[0x8c];
    char unk8c;
    void FUN_009F3A00(float, int);
    void FUN_009F3430();
    void FUN_009EB020(float a, int b);
};

__forceinline float upper(float x, float hi)
{
    return x < hi ? x : hi;
}
__forceinline float lower(float x, float lo)
{
    return x < lo ? lo : x;
}
__forceinline float clamp(float x, float lo, float hi)
{
    return lower(upper(x, hi), lo);
}
// Computes the clamped projection of a point onto a segment.

struct Pair
{
    int x, y;
};
struct Edge
{
    int a, b, c;
};
struct Face
{
    int a, b, c, d, id, e;
};
struct Flag
{
    char value;
    char pad[39];
};
struct FUN_009F3600_this
{
    void FUN_009F3600(const Pair *);
};
unsigned *__fastcall FUN_009EB170(unsigned *);
struct ScaleformObject
{
    char pad0[0x84];
    Flag *flags;
    int flagCount;
    char active;
    char pad8d[3];
    int unk90;
    char pad94[0x88];
    unsigned pairCount;
    char pad120[8];
    Pair **pairs;
    char pad12c[0x4c];
    unsigned faceCount;
    char pad17c[8];
    Face **faces;
    char pad188[0x2c];
    unsigned edgeCount;
    char pad1b8[8];
    Edge **edges;
    void FUN_009E9FE0(unsigned);
    void FUN_009F3660(int, int, int, int);
    ScaleformObject *FUN_009EB1E0(ScaleformObject *, Flag *, int);
};
// Initializes the object and copies indexed entries from another object.

struct Part
{
    void FUN_009D0C90();
};
struct FUN_009EB350 : Part
{
    int pad0[5];
    Part a;
    int pad1[4];
    Part b;
    int padAlloc[6];
    void *allocation;
    Part c;
    int padD[4];
    Part d;
    int padE[4];
    Part e;
};
namespace GMemory
{
void __stdcall Free(void *);
}
// Destroys embedded Scaleform parts and releases the allocation.

float FUN_009EB050(short *, short *, short *);

__forceinline void blend(short *p, short *a, short *b)
{
    float t = FUN_009EB050(p, a, b);
    unsigned x = *(unsigned *)(a + 2), y = *(unsigned *)(b + 2);
    float blue = (float)(x & 255);
    float green = (float)((x >> 8) & 255);
    float red = (float)((x >> 16) & 255);
    unsigned r = (unsigned)(float)(red + t * ((float)((y >> 16) & 255) - red));
    unsigned g = (unsigned)(float)(green + t * ((float)((y >> 8) & 255) - green));
    unsigned bl = (unsigned)(float)(blue + t * ((float)(y & 255) - blue));
    *(unsigned *)(p + 2) |= ((r << 8 | g) << 8 | bl);
}
// Interpolates packed color components at clipped vertices.

float FUN_009EB050(short *, short *, short *);
struct Vertex
{
    short x, y;
    unsigned color;
};
// Interpolates vertex colors for clipped vertices.
__forceinline void interpolate(Vertex *out, Vertex *a, Vertex *b)
{
    unsigned ac = a->color, bc = b->color;
    if (ac == bc)
    {
        out->color = ac;
        return;
    }
    float t = FUN_009EB050((short *)out, (short *)a, (short *)b);
    float a0 = (float)(unsigned char)ac;
    float a1 = (float)((unsigned char *)&a->color)[1];
    float a2 = (float)((unsigned char *)&a->color)[2];
    float a3 = (float)((unsigned char *)&a->color)[3];
    unsigned c3 = (unsigned)(float)(a3 + t * ((float)((unsigned char *)&b->color)[3] - a3));
    unsigned c2 = (unsigned)(float)(a2 + t * ((float)((unsigned char *)&b->color)[2] - a2));
    unsigned c1 = (unsigned)(float)(a1 + t * ((float)((unsigned char *)&b->color)[1] - a1));
    unsigned c0 = (unsigned)(float)(a0 + t * ((float)(unsigned char)bc - a0));
    out->color = (((c3 << 8) | c2) << 8 | c1) << 8 | c0;
}
__forceinline void interpolateShared(Vertex *out, Vertex *a, Vertex *b, unsigned &bc)
{
    unsigned ac = a->color;
    bc = b->color;
    if (ac == bc)
    {
        out->color = ac;
        return;
    }
    float t = FUN_009EB050((short *)out, (short *)a, (short *)b);
    float a0 = (float)(unsigned char)ac;
    float a1 = (float)((unsigned char *)&a->color)[1];
    float a2 = (float)((unsigned char *)&a->color)[2];
    float a3 = (float)((unsigned char *)&a->color)[3];
    unsigned c3 = (unsigned)(float)(a3 + t * ((float)((unsigned char *)&b->color)[3] - a3));
    unsigned c2 = (unsigned)(float)(a2 + t * ((float)((unsigned char *)&b->color)[2] - a2));
    unsigned c1 = (unsigned)(float)(a1 + t * ((float)((unsigned char *)&b->color)[1] - a1));
    unsigned c0 = (unsigned)(float)(a0 + t * ((float)(unsigned char)bc - a0));
    out->color = (((c3 << 8) | c2) << 8 | c1) << 8 | c0;
}

// Appends the three 16-bit fields of every 12-byte entry of this table to a
// 16-bit vector. Stand-in class for the object at ecx (the class is not known
// from the exe yet).

struct Entry12
{
    unsigned short a;
    unsigned short pad2;
    unsigned short b;
    unsigned short pad6;
    unsigned short c;
    unsigned short pad10;
};

struct U16Vec
{
    unsigned short *data;
    int size;
    void FUN_009D1820(unsigned int n);
};

struct Dest
{
    char pad0[0x14];
    U16Vec vec;
};

class Owner
{
  public:
    char pad0[0x70];
    unsigned int count;
    char pad74[8];
    Entry12 **chunks;
    void FUN_009EBDC0(void *p);
    void Fill(void *p1, Dest *out);
};

// From src/ThirdParty_Scaleform/0x009EB020_FUN_009EB020.cpp
// FUNCTION: 0x009EB020
void Obj::FUN_009EB020(float a, int b)
{
    FUN_009F3A00(a, b);
    if (unk8c)
        FUN_009F3430();
}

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

// From src/ThirdParty_Scaleform/0x009EB1E0_FUN_009EB1E0.cpp
// FUNCTION: 0x009EB1E0
ScaleformObject *ScaleformObject::FUN_009EB1E0(ScaleformObject *src, Flag *f, int count)
{
    FUN_009EB170((unsigned *)this);
    unk90 = 0;
    flags = f;
    flagCount = count;
    if (f && !count)
        flags = 0;
    active = 0;
    for (unsigned i = 0; i < src->pairCount; ++i)
        ((FUN_009F3600_this *)this)->FUN_009F3600(&src->pairs[i >> 10][i & 1023]);
    count = flags ? flagCount : 0;
    for (unsigned j = 0; j < src->faceCount; ++j)
    {
        unsigned id = src->faces[j >> 6][j & 63].id - 1;
        if ((int)id < count && flags[id].value)
        {
            id |= 0x40000000;
            active = 1;
        }
        src->FUN_009E9FE0(j);
        unsigned n = src->edgeCount;
        for (unsigned k = 0; k < n; ++k)
        {
            Edge *e = &src->edges[k >> 10][k & 1023];
            FUN_009F3660(e->a, e->b, e->c, id);
        }
    }
    return this;
}

// From src/ThirdParty_Scaleform/0x009EB350_FUN_009EB350.cpp
// FUNCTION: 0x009EB350
void __fastcall FUN_009EB350(FUN_009EB350 *self)
{
    self->e.FUN_009D0C90();
    self->d.FUN_009D0C90();
    self->c.FUN_009D0C90();
    if (self->allocation)
        GMemory::Free(self->allocation);
    self->b.FUN_009D0C90();
    self->a.FUN_009D0C90();
    self->FUN_009D0C90();
}

// From src/ThirdParty_Scaleform/0x009EB390_FUN_009EB390.cpp
// FUNCTION: 0x009EB390
void FUN_009EB390(short *a, short *b, short *c, unsigned x, unsigned y, unsigned z)
{
    if (x & 0xc0000000)
    {
        if (y & 0xc0000000)
        {
            if (!(z & 0xc0000000))
            {
                *(unsigned *)(a + 2) |= *(unsigned *)(c + 2) & 0xffffff;
                *(unsigned *)(b + 2) |= *(unsigned *)(c + 2) & 0xffffff;
            }
        }
        else if (z & 0xc0000000)
        {
            *(unsigned *)(a + 2) |= *(unsigned *)(b + 2) & 0xffffff;
            *(unsigned *)(c + 2) |= *(unsigned *)(b + 2) & 0xffffff;
        }
        else
            blend(a, b, c);
    }
    else if (y & 0xc0000000)
    {
        if (z & 0xc0000000)
        {
            *(unsigned *)(b + 2) |= *(unsigned *)(a + 2) & 0xffffff;
            *(unsigned *)(c + 2) |= *(unsigned *)(a + 2) & 0xffffff;
        }
        else
            blend(b, a, c);
    }
    else if (z & 0xc0000000)
        blend(c, a, b);
}

// From src/ThirdParty_Scaleform/0x009EB820_FUN_009EB820.cpp
// FUNCTION: 0x009EB820
void FUN_009EB820(Vertex *a, Vertex *b, Vertex *c, unsigned x, unsigned y, unsigned z)
{
    unsigned cachedColor;
    if (x & 0xc0000000)
    {
        if (y & 0xc0000000)
        {
            if (!(z & 0xc0000000))
            {
                a->color = c->color;
                b->color = c->color;
            }
        }
        else if (z & 0xc0000000)
        {
            a->color = b->color;
            c->color = b->color;
        }
        else
            interpolateShared(a, b, c, cachedColor);
    }
    else if (y & 0xc0000000)
    {
        if (z & 0xc0000000)
        {
            b->color = a->color;
            c->color = a->color;
        }
        else
            interpolateShared(b, a, c, cachedColor);
    }
    else if (z & 0xc0000000)
        interpolate(c, a, b);
}

// From src/ThirdParty_Scaleform/0x009EBF50_FUN_009EBF50.cpp
// FUNCTION: 0x009EBF50
void Owner::Fill(void *p1, Dest *out)
{
    unsigned int i = 0;
    if (count > i)
    {
        U16Vec *v = &out->vec;
        do
        {
            Entry12 *chunk = chunks[i >> 6];
            Entry12 *e = &chunk[i & 0x3f];
            unsigned short c = e->c;
            unsigned short b = e->b;
            unsigned short a = e->a;
            unsigned int n = v->size + 1;
            v->FUN_009D1820(n);
            v->data[n - 1] = a;
            n = v->size + 1;
            v->FUN_009D1820(n);
            v->data[n - 1] = b;
            n = v->size + 1;
            v->FUN_009D1820(n);
            i = i + 1;
            v->data[n - 1] = c;
        } while (i < count);
    }
    FUN_009EBDC0(p1);
}
