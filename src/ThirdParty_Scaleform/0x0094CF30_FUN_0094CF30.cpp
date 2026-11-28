#include "gfx/GRefCount.h"
#include "GFxResource.h" // verified class header (tools/adopt.py)
struct GMatrix2D
{
    float a, b, c, d, e, f;
    void SetIdentity();
};
struct GFxResource;
struct State
{
    void FUN_009CEE50(int, GFxResource *, const float *);
};

int FUN_00990C10(int);
void __fastcall FUN_009449A0(unsigned *p)
{
    p[2] = 0;
    p[1] = 0;
    p[0] = 0;
    p[6] = 0;
    p[5] = 0;
    p[4] = 0;
    p[3] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    *((unsigned char *)p + 0x34) = 0;
    *((unsigned char *)p + 0x35) = 0;
}
unsigned *__fastcall FUN_0094CA60(unsigned *p)
{
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    FUN_009449A0(p);
    return p;
}
struct GFxArrayData
{
    State *data;
    int size, capacity;
    void FUN_009478A0(unsigned);
};
struct FUN_00944980_context
{
    int a, b;
    short c, d;
    void FUN_00944980(unsigned short);
};
struct Image
{
    virtual void f0();
    virtual int width();
    virtual int height();
};
struct ImageResource : GFxResource
{
    Image *image;
};
struct Rect
{
    float x, y, w, h;
};
struct Path
{
    union {
        unsigned p[7];
        struct
        {
            int x, y, z;
        };
    };
    unsigned q[7];
    void FUN_00946840(int, int, int);
    void FUN_0094BE20(int, int, int);
    void FUN_00946330(FUN_00944980_context *, void *);
};
struct Array
{
    void *data;
    int size, capacity;
    void FUN_00947A50(unsigned);
};
static struct
{
    virtual void f0();
    virtual void f1();
    virtual void f2(Rect *);
    Rect rect;
    int pad14[6];
    unsigned char flags;
    char pad2d[15];
    int unk3c[5];
    FUN_00944980_context context;
    GFxArrayData array;
    int pad68[3];
    float unk74;
    __forceinline void SetRect(Rect *r, int w, int h)
    {
        flags |= 1;
        r->x = 0.0;
        r->y = 0.0;
        r->w = (float)(w * 20.0);
        r->h = (float)(h * 20.0);
        f2(r);
    }
    // Initializes the resource and builds its rectangular outline.
    // FUNCTION: 0x0094CF30
    __declspec(noinline) void FUN_0094CF30(GFxResource *resource, bool mode)
    {
        Image *image = static_cast<ImageResource *>(resource)->image;
        int w = image ? image->width() : 0;
        image = static_cast<ImageResource *>(resource)->image;
        int h = image ? image->height() : 0;
        array.FUN_009478A0(1);
        GMatrix2D matrix;
        matrix.SetIdentity();
        array.data->FUN_009CEE50(mode ? 0x41 : 0x43, resource, &matrix.a);
        SetRect(&rect, w, h);
        flags |= 0x10;
        unk74 = 0.0;
        context.FUN_00944980(0x20);
        flags |= 4;
        Path path;
        FUN_0094CA60(path.p);
        path.x = 0;
        path.y = 1;
        path.z = 0;
        path.FUN_00946840(0, 0, 0);
        int iw = FUN_00990C10(w);
        path.FUN_0094BE20(iw, 0, 0);
        int ih = FUN_00990C10(h);
        path.FUN_0094BE20(0, ih, 0);
        path.FUN_0094BE20(-iw, 0, 0);
        path.FUN_0094BE20(0, -ih, 0);
        path.FUN_00946330(&context, unk3c);
        Array *a = (Array *)&path.q[0];
        a->FUN_00947A50(0);
        if (a->data)
            GMemory::Free(a->data);
    }
} instance;
void Emit(GFxResource *r, bool b)
{
    instance.FUN_0094CF30(r, b);
}
