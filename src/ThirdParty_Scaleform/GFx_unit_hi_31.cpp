namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GASColorObject
{
  public:
    GASColorObject(int value, int zero);
};
inline void *operator new(unsigned int, void *p)
{
    return p;
}
class GASColorCtorFunction
{
  public:
    GASColorObject *vfunction13(int value);
};
// Allocates and constructs a color object.
// From src/ThirdParty_Scaleform/0x009BAB30_FUN_009BAB30.cpp
// FUNCTION: 0x009BAB30
GASColorObject *GASColorCtorFunction::vfunction13(int value)
{
    void *p = GMemory::Alloc(0x38);
    if (p)
    {
        ((unsigned int *)p)[1] = 0x56471e89;
        ((unsigned int *)p)[2] = 0x9fe1234a;
        return new (p) GASColorObject(value, 0);
    }
    return 0;
}

struct Object
{
    char pad[0x1d8];
    int unk1D8;
    int unk1DC;
};
struct Argument
{
    Object *object;
};
struct Interface
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30(Argument *, void *, void *, bool *);
};
struct Context
{
    int pad[4];
    Interface interface;
};
// Invokes the embedded interface for two adjacent fields.
// From src/ThirdParty_Scaleform/0x009C6770_FUN_009C6770.cpp
// FUNCTION: 0x009C6770
void __fastcall FUN_009C6770(Context *self, void *, Argument *arg, char *data)
{
    bool flag = false;
    self->interface.f30(arg, &arg->object->unk1D8, data, &flag);
    bool flag2 = false;
    self->interface.f30(arg, &arg->object->unk1DC, data + 0x10, &flag2);
}

struct GMatrix2D
{
    float a, b, c, d, e, f;
    void SetIdentity();
    void SetInverse(const GMatrix2D &);
};
struct Input
{
    char pad[0x38];
    GMatrix2D matrix;
    char pad50[4];
    float x0, y0, x3, y3;
    char pad64[4];
    float x1, y1, x2, y2;
    void FUN_009D42A0(float *, float *);
};
struct Rect
{
    float x, y, z, w;
    Rect()
    {
    }
    void SetRect(float a, float b, float width, float height)
    {
        x = a;
        y = b;
        z = a + width;
        w = b + height;
    }
    Rect(float a, float b, float c, float d) : x(a), y(b), z(c), w(d)
    {
    }
    Rect(const Rect &r) : x(r.x), y(r.y), z(r.z), w(r.w)
    {
    }
};
__forceinline void apply(GMatrix2D *m, float *x, float *y)
{
    float a = *x, b = *y;
    *x = b * m->b + a * m->a + m->c;
    *y = b * m->e + m->d * a + m->f;
}
__forceinline float minimum(const float &a, const float &b)
{
    return a < b ? a : b;
}
__forceinline float maximum(const float &a, const float &b)
{
    return a > b ? a : b;
}
__forceinline bool Intersects(const Rect &q, const Rect &c)
{
    return q.w >= c.y && c.w >= q.y && c.z >= q.x && q.z >= c.x;
}
__forceinline float minimum2(const float &a, const float &b)
{
    return a > b ? b : a;
}
__forceinline bool Clip(Rect &q, Rect c)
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
__forceinline float Scale(float *x, float *y, float f)
{
    *x *= f;
    *y *= f;
    return f;
}
struct Entry
{
    float x, y, z, w, u, v, s, t;
    volatile int color;
};
static struct
{
    float scale;
    Entry entries[9];
    int count;
    int value;
    // Builds transformed and clipped rectangles.
    // From src/ThirdParty_Scaleform/0x009D5230_FUN_009D5230.cpp
    // FUNCTION: 0x009D5230
    __declspec(noinline) void FUN_009D5230(Input *p, Rect *clip, float factor, int v)
    {
        value = v;
        scale = 1.0f / factor;
        Rect r[9] = {
            Rect(p->x0, p->y0, p->x1, p->y1), Rect(p->x1, p->y0, p->x2, p->y1), Rect(p->x2, p->y0, p->x3, p->y1),
            Rect(p->x0, p->y1, p->x1, p->y2), Rect(p->x1, p->y1, p->x2, p->y2), Rect(p->x2, p->y1, p->x3, p->y2),
            Rect(p->x0, p->y2, p->x1, p->y3), Rect(p->x1, p->y2, p->x2, p->y3), Rect(p->x2, p->y2, p->x3, p->y3)};
        count = 0;
        float x = clip->x, y = clip->y, sx = 1.0f / float(clip->z - clip->x), sy = 1.0f / float(clip->w - clip->y);
        GMatrix2D m;
        m.SetIdentity();
        m.SetInverse(p->matrix);
        for (int i = 0; i < 9; i++)
        {
            Rect &q = r[i];
            apply(&m, &q.x, &q.y);
            apply(&m, &q.z, &q.w);
            Clip(q, Rect(*clip));
            if (!(q.x >= q.z) && !(q.y >= q.w))
            {
                Entry &e = entries[count];
                e.x = q.x;
                e.y = q.y;
                e.z = q.z;
                e.w = q.w;
                p->FUN_009D42A0(&e.x, &e.y);
                p->FUN_009D42A0(&e.z, &e.w);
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
} object;

void use(Input *p, Rect *r, float a, int b)
{
    object.FUN_009D5230(p, r, a, b);
}
