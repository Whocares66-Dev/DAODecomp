// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR

#define _interlockedbittestandset win_interlockedbittestandset
#define _interlockedbittestandreset win_interlockedbittestandreset
#include <GRenderer/EventHandler.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include <math.h>

#pragma intrinsic(_ReadWriteBarrier)

class GFxGlyphRasterCache
{
  public:
    class TextureEventHandler
    {
      public:
        TextureEventHandler() throw();
    };
};

struct ScaleformSettings00947160
{
    unsigned storage[0x50 / sizeof(unsigned)];
};

ScaleformSettings00947160 *__fastcall FUN_00947160(ScaleformSettings00947160 *) throw();
extern unsigned DAT_00C1965C[];

class GFxFontResource
{
  public:
    class DisposeHandler
    {
      public:
        virtual ~DisposeHandler() throw()
        {
        }
        virtual void vf04();
    };
};

class GFxFontCacheManagerImpl
{
  public:
    class FontDisposeHandler : public GFxFontResource::DisposeHandler
    {
      public:
        virtual ~FontDisposeHandler() throw()
        {
        }
        GFxFontCacheManagerImpl *owner;
    };

    class RenEventHandler : public GRenderer::EventHandler
    {
      public:
        virtual ~RenEventHandler() throw()
        {
        }
        GFxFontCacheManagerImpl *owner;
    };

    int unk00;
    FontDisposeHandler disposeHandler;
    RenEventHandler renHandler;
    volatile unsigned char unk14, unk15, unk16;
    volatile int unk18, unk1C;
    int unk20, unk24, unk28, unk2C;
    void *unk30[2];
    unsigned char pad38[0x7e8 - 0x38];
    unsigned char lookup[256];
    volatile int unk8E8, unk8EC, unk8F0, unk8F4, unk8F8;
    void *unk8FC[2];
    volatile int unk904;
    volatile float unk908, unk90C;
    int unk910, unk914, unk918;
    float unk91C;
    int unk920, unk924, unk928, unk92C, unk930;
    bool unk934;
    ScaleformSettings00947160 settings[2];
    int unk9D8;
    float unk9DC, unk9E0;
    float matrix[6];
    unsigned lockStorage[sizeof(GLock) / sizeof(unsigned)];

    GFxFontCacheManagerImpl();
};

// Initializes the font cache handlers, default settings, skew matrix, and size
// lookup table.
// From src/ThirdParty_Scaleform/0x00973FC0_FUN_00973FC0.cpp
// FUNCTION: 0x00973FC0
GFxFontCacheManagerImpl::GFxFontCacheManagerImpl() : unk00(0)
{
    unk14 = 0;
    unk15 = 1;
    unk16 = 1;
    unk18 = 1;
    unk1C = 1;
    void **list = unk30;
    unk20 = 0;
    unk24 = 0;
    _ReadWriteBarrier();
    unk28 = 127;
    unk2C = 0;
    list[1] = list[0] = list;
    reinterpret_cast<GFxGlyphRasterCache::TextureEventHandler *>(pad38)
        ->GFxGlyphRasterCache::TextureEventHandler::TextureEventHandler();

    unk8E8 = 0;
    unk8EC = 0;
    unk8F0 = 0;
    unk8F4 = 127;
    unk8F8 = 0;
    void **list2 = unk8FC;
    list2[0] = list2;
    list2[1] = list2;
    unk904 = 0;
    unk908 = 1.0f;
    unk90C = 1.0f;
    _ReadWriteBarrier();
    unk910 = 3;
    _ReadWriteBarrier();
    unk91C = 4.0f;
    unk914 = 2;
    unk918 = 2;
    _ReadWriteBarrier();

    unk920 = 0;
    unk924 = 0;
    unk928 = 0;
    unk92C = 0;
    unk930 = 64;
    unk934 = false;
    FUN_00947160(&settings[0]);
    FUN_00947160(&settings[1]);

    unk9DC = 0.3f;
    unk9E0 = 0.055f;
    unk9D8 = 512;
    reinterpret_cast<GMatrix2D *>(matrix)->SetIdentity();
    reinterpret_cast<GLock *>(lockStorage)->GLock::GLock(0);

    float tmp[6];
    tmp[0] = 1.0f;
    tmp[1] = tanf(-unk9DC);
    tmp[2] = 0.0f;
    tmp[3] = tanf(0.0f);
    tmp[4] = 1.0f;
    tmp[5] = 0.0f;

    float *dest = matrix;
    float *source = tmp;
    dest[0] = source[0];
    dest[1] = source[1];
    dest[2] = source[2];
    double shear = static_cast<volatile float *>(source)[3];
    _ReadWriteBarrier();
    dest[3] = static_cast<float>(shear);
    dest[4] = source[4];
    dest[5] = source[5];

    disposeHandler.owner = this;
    renHandler.owner = this;
    unsigned n = 0;
    unsigned i = 0;
    do
    {
        if (i > DAT_00C1965C[n])
            ++n;
        lookup[i] = static_cast<unsigned char>(n);
        ++i;
    } while (i < 256);
}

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
// From src/ThirdParty_Scaleform/0x0097A8E0_FUN_0097A8E0.cpp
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

#include "gfx/GRefCount.h"
#include "GFxTextFilter.h" // verified class header (tools/adopt.py)
#include "GFxStream.h"     // verified class header (tools/adopt.py)

typedef unsigned int size_t;
// Stream operations not yet present in the consolidated header.
void FUN_00910540(GFxStream *, const char *, ...);
void *FUN_00416D80(unsigned);
void FUN_0092A5D0();
class GFxSwfEvent
{
  public:
    int a, b;
    short c;
    char d, e, f, g;
    int h;
    GFxSwfEvent() : a(0), b(0), c(0), d(0), e(-1), f(0), g(0), h(0)
    {
    }
    void Read(GFxStream *, unsigned);
};
template <class T> class GArrayDataBase
{
  public:
    T *data;
    unsigned size;
    void Resize(unsigned);
    __forceinline void PushBack(T value)
    {
        unsigned n = size + 1;
        Resize(n);
        data[n - 1] = value;
    }
};
struct FilterData
{
    unsigned char type, a, b, c;
    unsigned short x, y;
    unsigned z;
};
unsigned FUN_009D6AF0(GFxStream *, FilterData *);
class ScaleformObject
{
  public:
    int unk0, unk4;
    char *unk8;
    float unkC[8], unk2C[6];
    int unk44;
    float unk48;
    unsigned unk4C, unk50;
    unsigned short unk54;
    char unk56, unk57;
    GFxTextFilter *unk58;
    int unk5C;
    GArrayDataBase<GFxSwfEvent *> unk60;
    void FUN_009575E0(GFxStream *, int, unsigned);
};
// Reads a placement tag and its optional transform, filters, and event actions.
// From src/ThirdParty_Scaleform/0x009575E0_FUN_009575E0.cpp
// FUNCTION: 0x009575E0
void ScaleformObject::FUN_009575E0(GFxStream *s, int tag, unsigned version)
{
    unk4 = tag;
    bool verbose = s->IsVerboseParse();
    if (unk4 == 4)
    {
        unk50 = (unsigned short)s->ReadU16();
        unk4C = (unsigned short)s->ReadU16();
        s->ReadMatrix((GRenderer::Matrix *)unk2C);
        if (verbose)
        {
            FUN_00910540(s, "  CharId = %d\n  depth = %d\n  mat = \n", (unsigned short)unk50, unk4C);
            s->LogParseClass(*(GRenderer::Matrix *)unk2C);
        }
        int end = s->Tell();
        if (end < s->GetTagEndPosition())
        {
            s->ReadCxformRgb((GRenderer::Cxform *)unkC);
            if (verbose)
            {
                FUN_00910540(s, "  cxform:\n");
                s->LogParseClass(*(GRenderer::Cxform *)unkC);
            }
        }
    }
    else if (unk4 == 0x1a || unk4 == 0x46)
    {
        unsigned char flags, move, mat, cx, ratio, name, clip, hasChar;
        flags = s->ReadU8();
        unsigned char more = 0;
        hasChar = (flags >> 1) & 1;
        move = flags & 1;
        if (unk4 == 0x46)
            more = s->ReadU8();
        unk4C = s->ReadU16();
        if (hasChar)
            unk50 = s->ReadU16();
        mat = flags & 4;
        if (mat)
        {
            unk56 = 1;
            s->ReadMatrix((GRenderer::Matrix *)unk2C);
        }
        cx = flags & 8;
        if (cx)
        {
            unk57 = 1;
            s->ReadCxformRgba((GRenderer::Cxform *)unkC);
        }
        ratio = flags & 16;
        if (ratio)
            unk48 = (float)(s->ReadU16() / 65535.0);
        name = flags & 32;
        if (name)
            unk8 = s->ReadString();
        clip = flags & 64;
        if (clip)
            unk54 = s->ReadU16();
        if (verbose)
        {
            FUN_00910540(s, "  depth = %d\n", unk4C);
            if (flags & 2)
                FUN_00910540(s, "  char id = %d\n", (unsigned short)unk50);
            if (mat)
            {
                FUN_00910540(s, "  mat:\n");
                s->LogParseClass(*(GRenderer::Matrix *)unk2C);
            }
            if (cx)
            {
                FUN_00910540(s, "  cxform:\n");
                s->LogParseClass(*(GRenderer::Cxform *)unkC);
            }
            if (ratio)
                FUN_00910540(s, "  ratio: %f\n", unk48);
            if (name)
                FUN_00910540(s, "  name = %s\n", unk8 ? unk8 : "<null>");
            if (clip)
                FUN_00910540(s, "  ClipDepth = %d\n", unk54);
        }
        if (more & 1)
        {
            struct
            {
                FilterData f0, f1, f2, f3;
            } filters;
            unsigned n = FUN_009D6AF0(s, &filters.f0);
            if (n)
            {
                if (!unk58)
                {
                    void *p = FUN_00416D80(0x24);
                    GFxTextFilter *replacement = p ? ::new (p) GFxTextFilter : 0;
                    if (unk58)
                        unk58->Release();
                    unk58 = replacement;
                }
                for (unsigned i = 0; i < n; i++)
                {
                    FilterData &f = (&filters.f0)[i];
                    if ((f.type & 15) == 1)
                    {
                        unk58->BlurX = f.a;
                        unk58->BlurY = f.b;
                        unk58->BlurStrength = f.c;
                    }
                    else if ((f.type & 15) == 0 || (f.type & 15) == 2)
                    {
                        unk58->ShadowFlags = f.type & 0xf0;
                        unk58->ShadowBlurX = f.a;
                        unk58->ShadowBlurY = f.b;
                        unk58->ShadowStrength = f.c;
                        unk58->ShadowAlpha = (unsigned char)(f.z >> 24);
                        unk58->ShadowAngle = f.x;
                        unk58->ShadowDistance = f.y;
                        unk58->ShadowOffsetX = 0;
                        unk58->ShadowOffsetY = 0;
                        unk58->ShadowColor = f.z;
                        unk58->UpdateShadowOffset();
                    }
                }
            }
        }
        if (more & 2)
        {
            unsigned char blend = s->ReadU8();
            if (verbose)
                FUN_00910540(s, "  blend mode = %d\n", blend);
            if (blend < 1 || blend > 14)
                blend = 1;
            unk44 = blend;
        }
        if (more & 4)
            s->ReadU8();
        if (flags & 128)
        {
            s->ReadU16();
            bool wide = version >= 6 || unk4 == 0x46;
            unsigned all = wide ? s->ReadU32() : s->ReadU16();
            if (verbose)
                FUN_00910540(s, "  actions: flags = 0x%X\n", all);
            for (;;)
            {
                s->Align();
                unsigned f = wide ? s->ReadU32() : s->ReadU16();
                if (!f)
                    break;
                void *memory = GMemory::Alloc(0x14);
                GFxSwfEvent *e = memory ? ::new (memory) GFxSwfEvent : 0;
                e->Read(s, f);
                unk60.PushBack(e);
            }
        }
        if (hasChar && move)
        {
            unk5C = 2;
            if (verbose)
            {
                FUN_00910540(s, "    * (replace)\n");
                return;
            }
        }
        else if (move)
        {
            unk5C = 1;
            if (verbose)
            {
                FUN_00910540(s, "    * (move)\n");
                return;
            }
        }
        else if (hasChar)
            unk5C = 0;
    }
}
