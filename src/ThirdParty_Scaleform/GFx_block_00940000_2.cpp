#include "gfx/GArray.h"
#include "gfx/GMatrix2D.h"
#include "gfx/GMemory.h"
#include <new>

struct Item
{
    int id;
    float value;

    Item() : id(-1), value(0.0f)
    {
    }
};

// Resizes an array and constructs each newly added element in place.

namespace GRenderer
{
struct Cxform
{
    float m[8];
    Cxform();
};
} // namespace GRenderer
struct Src943A50
{
    int a[7];
};
struct Obj943A50
{
    int a;
    short b;
    char c, d, e, f, g, h;
    int i;
    short j;
    char k, l, m, n, o, p;
    int q;
    short r, s;
    void Init()
    {
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        e = 0;
        f = 0;
        g = 0;
        h = 0;
        i = 0;
        j = 0;
        k = 0;
        l = 0;
        m = 0;
        n = 0;
        o = 0;
        p = 0;
        q = 0;
        r = 0;
        s = 0;
    }
    void Copy(const Src943A50 &);
};
struct TextDef
{
    char pad[0x10];
    GRectF rect;
    GMatrix2D matrix;
    char pad38[12];
    unsigned char flags;
};
struct RenderContext
{
    char pad[0x1c];
    int flags;
};
struct DisplayContext
{
    RenderContext *context;
};
struct View
{
    char pad[0x88];
    GRectF rect;
};
struct TextData
{
    char pad[0xcc];
    unsigned char flags;
    char padcd[3];
    Src943A50 src;
    void FUN_009B0780(DisplayContext *, GMatrix2D *, GRenderer::Cxform *, bool, Obj943A50 *, int);
};
class GFxStaticTextCharacter
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual View *v16();
    char pad[0x68];
    TextDef *def;
    TextData data;
    void FUN_0097B040(GMatrix2D *);
    void FUN_0097B100(GRenderer::Cxform *);
    void Display(DisplayContext *);
};
// Draws static text when its transformed bounds are visible or rendering is
// forced.

struct Data
{
    int unk00, unk04, unk08, unk0C, unk10;
    int pad14;
    volatile float unk18, unk1C;
    float unk20;
    unsigned short unk24;
    Data *Init();
};
// The text record list (an array of 0x28-byte records); AddRecord allocates, initializes and appends one.
struct GFxStaticTextRecordList
{
    GArrayDataBase<Data *> Records;
    Data *AddRecord();
};

// Allocates and initializes an object, then appends it to the array.

// From src/ThirdParty_Scaleform/0x00943320_FUN_00943320.cpp
// FUNCTION: 0x00943320 GArrayDataBase<Item>::Resize
template void GArrayDataBase<Item>::Resize(UPInt);

// From src/ThirdParty_Scaleform/0x00943B80_FUN_00943B80.cpp
// FUNCTION: 0x00943B80
void GFxStaticTextCharacter::Display(DisplayContext *ctx)
{
    TextDef *d = def;
    Obj943A50 obj;
    GMatrix2D mat;
    FUN_0097B040(&mat);
    bool visible;
    {
        GRectF bounds;
        mat.EncloseTransform(&bounds, d->rect);
        GRectF *clip = &v16()->rect;
        visible = clip->Bottom >= bounds.Top && bounds.Bottom >= clip->Top && bounds.Right >= clip->Left &&
                  clip->Right >= bounds.Left;
    }
    if (visible || (ctx->context->flags & 0x100))
    {
        obj.Init();
        obj.Copy(data.src);
        if (d->flags & 1)
        {
            obj.d |= 3;
            obj.l |= 3;
        }
        mat.Prepend(d->matrix);
        GRenderer::Cxform cx;
        FUN_0097B100(&cx);
        data.FUN_009B0780(ctx, &mat, &cx, (unsigned char)(data.flags >> 1) & 1, &obj, 0);
        data.flags &= ~2;
    }
}

// From src/ThirdParty_Scaleform/0x00943D70_FUN_00943D70.cpp
// FUNCTION: 0x00943D70
Data *GFxStaticTextRecordList::AddRecord()
{
    Data *p = (Data *)GMemory::Alloc(0x28);
    if (p)
    {
        p = p->Init();
        if (p)
            Records.PushBack(p);
    }
    else
    {
        p = (Data *)0;
    }
    return p;
}
