// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxTextureGlyph.h"
#include "GFxTextureGlyphData.h"
void *__stdcall FUN_00419220(unsigned);
struct RefOps
{
    void(__fastcall *AddRef)(GFxTextureGlyphData *);
    void(__fastcall *Release)(GFxTextureGlyphData *, int);
};
__forceinline void *AllocateGlyphData()
{
    GFxTextureGlyphData *p = (GFxTextureGlyphData *)FUN_00419220(0x34);
    if (p)
    {
        p->RefCount = GFC_REFCOUNT_KEY1;
        p->pRefCountImpl = (GRefCountImpl *)UPInt(GFC_REFCOUNT_KEY2);
    }
    return p;
}
__forceinline bool GlyphPairEmpty(const unsigned *pair)
{
    return pair[0] == 0 && pair[1] == 0;
}
struct Rect
{
    float x1, y1, x2, y2;
};
struct RefCountedObject
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void bounds(Rect *);
    virtual void f6();
    virtual unsigned key();
};
void __fastcall FUN_00948990(RefCountedObject *);
struct FontOps
{
    void *a[6];
    RefCountedObject *(__thiscall *shape)(void *, unsigned, int);
    void *b[6];
    unsigned(__thiscall *count)(void *);
};
struct Font
{
    FontOps *ops;
};
struct FontHolder
{
    int pad[3];
    Font *font;
    GFxTextureGlyphData *data;
};
struct VecLike
{
    unsigned a, b, c, d;
    float x, y, z, w, q, r;
};
struct Owner
{
    VecLike *data;
    int count;
    void FUN_0097A6B0(const VecLike &);
};
struct LookupOwner
{
    unsigned *table;
    int *FUN_0097A850(unsigned *);
    void FUN_0097A8A0(unsigned *, unsigned *);
};
typedef struct
{
    int pad0, size, border, unkC, unk10;
    int pad14[(0x15c - 0x14) / 4];
    LookupOwner lookup;
    void FUN_0097A8E0(Owner *, FontHolder *);
} Context;
// Builds texture glyph records from font shapes.
// FUNCTION: 0x0097A8E0
void Context::FUN_0097A8E0(Owner *owner, FontHolder *font)
{
    if (font->font->ops->count(font->font))
    {
        GFxTextureGlyphData *data;
        void *mem = AllocateGlyphData();
        if (mem)
        {
            unsigned n = font->font->ops->count(font->font);
            data = ::new (mem) GFxTextureGlyphData(n, 0);
        }
        else
            data = 0;
        data->unk10 = size;
        data->unk14 = border;
        data->unk18 = unkC;
        data->unk1C = unk10;
        data->AddRef();
        if (font->data)
            font->data->Release();
        font->data = data;
        float scale = (float)(size / 1536.0);
        unsigned count = font->font->ops->count(font->font);
        for (unsigned i = 0; i < count; ++i)
        {
            GFxTextureGlyph *glyph = ((GFxTextureGlyph *)data)->FUN_00960000(i);
            if (GlyphPairEmpty(&glyph->unk10))
            {
                RefCountedObject *shape = font->font->ops->shape(font->font, i, 0);
                if (shape)
                {
                    Rect bounds;
                    shape->bounds(&bounds);
                    if ((float)(bounds.x2 - bounds.x1) > 0.0f && (float)(bounds.y2 - bounds.y1) > 0.0f)
                    {
                        float b = (float)border;
                        VecLike value;
                        value.x = scale * bounds.x1 - b;
                        value.y = scale * bounds.y1 - b;
                        value.z = b + scale * bounds.x2;
                        value.w = scale * bounds.y2 + b;
                        value.q = 0;
                        value.r = 0;
                        if ((float)(value.z - value.x) > 0.0f && (float)(value.w - value.y) > 0.0f)
                        {
                            value.c = -1;
                            value.d = -1;
                            value.a = (unsigned)font;
                            value.b = i;
                            unsigned k = shape->key();
                            unsigned key[3];
                            key[0] = (unsigned)font;
                            key[1] = (unsigned)shape;
                            key[2] = k;
                            int *found = lookup.FUN_0097A850(key);
                            if (found)
                            {
                                value.c = *found;
                            }
                            else
                            {
                                unsigned n = owner->count;
                                lookup.FUN_0097A8A0(key, &n);
                            }
                            owner->FUN_0097A6B0(value);
                        }
                    }
                    FUN_00948990(shape);
                }
            }
        }
        data->Release();
    }
}
