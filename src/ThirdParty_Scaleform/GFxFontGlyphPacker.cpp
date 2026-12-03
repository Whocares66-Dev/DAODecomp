// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontGlyphPacker.h"
#include "gfx/GImage.h"
#include <math.h>
#include <string.h>

// Generates packed alpha font texture images and populates texture glyphs.

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GMemory.h"
#include "gfx/GMatrix2D.h"

void __cdecl FUN_009E15D0(int, int, int, int, int, int, int, int, int);

struct RefCountedObject;

void __fastcall FUN_00948990(RefCountedObject *);

void __fastcall FUN_009E16E0(int *);

typedef void(__thiscall *Call3)(void *, void *, float, int);

typedef char(__thiscall *Call0)(void *);

typedef void(__thiscall *CallRow)(void *, unsigned, int, int);

void __fastcall FUN_009E2710(void *, int, void *, float, int);

char __fastcall FUN_009E22D0(void *);

void __fastcall FUN_009E1720(void *, int, unsigned, int, int);

typedef void *(__thiscall *GetImage)(void *, int, int);

typedef void(__thiscall *Setup)(void *, void *, float);

template <class T> __forceinline T minval(T a, T b)
{
    return a < b ? a : b;
}

template <class T> __forceinline T maxval(T a, T b)
{
    return a < b ? b : a;
}

struct Unknown
{
    float m0;
    float m1;
    float m2;
    float m3;
    float m4;
    float m5;
    float m6;
    float m7;
    void Update(float *p);
};

// Updates the paired float fields using the supplied eight-float values.

int __cdecl FUN_0090B0D0(char *dst, unsigned int size, const char *format, ...);

struct MatrixLike
{
    float values[8];
    void FUN_00979020(char *dst);
};

// Formats the eight stored floats as a four by two matrix.

struct FourValues
{
    int a, b, c, d;
};

// Function uses a four-value record, defaulting its first value to 0x30.

struct GFxArrayData
{
    void *data;
    unsigned unk4;
    unsigned capacity;
    void FUN_00979560(unsigned);
};

// Resizes the allocation according to the capacity flags.

struct VecLike
{
    unsigned a, b, c, d;
    float x, y, z, w, q, r;
    VecLike &FUN_00979600(const VecLike &other);
};

// Copies ten components from another value.

typedef struct
{
    int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void **unkC;
    unsigned int unk10;
    void FUN_00979670(unsigned int index);
} Unnamed;

// Allocates a block at the specified index, growing the pointer array as
// needed.

struct Elem
{
    int flag;
    unsigned a;
    int b;
    unsigned c;
    int d;
};

struct Data
{
    unsigned unk0;
    unsigned count;
    Elem elems[1];
};

struct Holder
{
    Data *data;
    void FUN_00979750(unsigned n);
    void FUN_00979F50(unsigned *p, unsigned hash);
};

__forceinline unsigned Hash(unsigned *p)
{
    return (p[0] >> 6) ^ p[2] ^ p[0];
}

void __fastcall FUN_009D78F0(Holder *);

// Resizes the table and reinserts its occupied entries.

struct Value12
{
    int a, b, c;
};

class FUN_00979F00_Class
{
  public:
    unsigned index;
    unsigned capacity;
    int unk8;
    Value12 **blocks;
    void FUN_00979670(unsigned);
    void FUN_00979F00(const Value12 &value);
};

// FUNCTION: 0x00911BC0 GFxTextureGlyphData::GFxTextureGlyphData

// FUNCTION: 0x00979600 GFxFontGlyphPacker::GlyphInfo::GlyphInfo

// From src/ThirdParty_Scaleform/0x00979670_FUN_00979670.cpp
// FUNCTION: 0x00979670
void Unnamed::FUN_00979670(unsigned int index)
{
    if (index >= unk8)
    {
        unsigned int n = unk10 + unk8;
        void **p = (void **)GMemory::Alloc(n * 4);
        if (unkC)
        {
            memcpy(p, unkC, unk4 * 4);
            if (unkC)
                GMemory::Free(unkC);
        }
        unk8 += unk10;
        unkC = p;
    }
    unkC[index] = GMemory::Alloc(0xc00);
    ++unk4;
}

// FUNCTION: 0x009796E0 std::garray<GFxFontGlyphPacker::GlyphInfo>::resize_impl
// FUNCTION: 0x009798A0 std::ghash_set<std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>,std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>::node_hashf,std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>::node_althashf,std::ghashset_entry<std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>,std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>::node_hashf> >::find_index_core<GFxFontGlyphPacker::GlyphGeometryKey>
// FUNCTION: 0x0097A6B0 std::garray_base<GFxFontGlyphPacker::GlyphInfo,std::garray<GFxFontGlyphPacker::GlyphInfo> >::push_back
// FUNCTION: 0x0097A850 std::ghash<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey,std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>,std::ghashset_cached_entry<GFxFontGlyphPacker::GlyphGeometryKey,GFxFontGlyphPacker::GlyphGeometryKey> >::get

// From src/ThirdParty_Scaleform/0x00979750_FUN_00979750.cpp
// FUNCTION: 0x00979750
void Holder::FUN_00979750(unsigned n)
{
    if (n <= 0)
    {
        FUN_009D78F0(this);
        return;
    }
    unsigned size;
    if (n < 8)
        size = 8;
    else
    {
        float a = (float)log((float)(n - 1));
        float b = (float)(a / 0.6931471824645996);
        float c = (float)(b + 1.0);
        size = 1 << (unsigned)c;
    }
    Holder h;
    h.data = 0;
    h.data = (Data *)GMemory::Alloc(size * 20 + 8);
    h.data->unk0 = 0;
    h.data->count = size - 1;
    for (unsigned i = 0; i < size; ++i)
        h.data->elems[i].flag = -2;
    if (data)
    {
        unsigned count = data->count;
        for (unsigned i = 0; i <= count; ++i)
        {
            Elem *e = &data->elems[i];
            if (e->flag != -2)
            {
                h.FUN_00979F50(&e->a, Hash(&e->a));
                e->flag = -2;
            }
        }
        GMemory::Free(data);
    }
    data = h.data;
}

// FUNCTION: 0x00979930
void GFxFontGlyphPacker::generateTextures(GTL::garray<GlyphInfo> *glyphs, UInt numTextures)
{
    UInt i, j;
    for (i = 0; i < numTextures; ++i)
    {
        int width = 0;
        int height = 0;
        for (j = 0; j < glyphs->size(); ++j)
        {
            const GlyphInfo &gi = (*glyphs)[j];
            if (gi.TextureIdx == i)
            {
                if (int(ceilf(gi.PixBounds.Right)) > width)
                    width = UInt(ceilf(gi.PixBounds.Right));
                if (int(ceilf(gi.PixBounds.Bottom)) > height)
                    height = UInt(ceilf(gi.PixBounds.Bottom));
            }
        }

        UInt texWidth = PackTextureConfig.TextureWidth;
        UInt texHeight = PackTextureConfig.TextureHeight;
        if (UInt(width) <= texWidth / 2)
        {
            texWidth = 1;
            while (texWidth < UInt(width))
                texWidth <<= 1;
        }
        if (UInt(height) <= texHeight / 2)
        {
            texHeight = 1;
            while (texHeight < UInt(height))
                texHeight <<= 1;
        }

        GPtr<GImageInfoBase> pimageInfo;
        GPtr<GFxImageResource> pimageRes;
        GFxResourceId textureId;
        Float xscale, yscale;
        {
            GPtr<GImage> pimage = *new GImage(GImage::Image_A_8, texWidth, texHeight);
            memset(pimage->pData, 0, texWidth * texHeight);
            for (j = 0; j < glyphs->size(); ++j)
            {
                GlyphInfo &gi = (*glyphs)[j];
                if (gi.TextureIdx == i)
                    rasterizeGlyph(pimage, &gi);
            }

            xscale = 1.0f / Float(pimage->Width);
            yscale = 1.0f / Float(pimage->Height);

            textureId = pTextureIdGen->GenerateNextId();

            GFxImageCreateInfo info(pimage, GFxResource::Use_FontTexture, pRenderConfig, pLog);
            info.ThreadedLoading = ThreadedLoading;
            pimageInfo = *(GImageInfoBase *)pImageCreator->CreateImage(reinterpret_cast<GUI::ImageCreateInfo &>(info));
            pimageRes = *new GFxImageResource(pimageInfo, GFxResource::Use_FontTexture);
        }

        for (j = 0; j < glyphs->size(); ++j)
        {
            GlyphInfo gi = (*glyphs)[j];
            if (gi.GlyphReuse != ~0u)
            {
                const GlyphInfo &gi2 = (*glyphs)[gi.GlyphReuse];
                gi.TextureIdx = gi2.TextureIdx;
                gi.PixBounds = gi2.PixBounds;
                gi.PixOrigin = gi2.PixOrigin;
            }
            if (gi.TextureIdx == i)
            {
                GPtr<GFxTextureGlyph> tg = *new GFxTextureGlyph;
                tg->SetImageResource(pimageRes);
                tg->UvBounds.Left = gi.PixBounds.Left * xscale;
                tg->UvBounds.Top = gi.PixBounds.Top * yscale;
                tg->UvBounds.Right = gi.PixBounds.Right * xscale;
                tg->UvBounds.Bottom = gi.PixBounds.Bottom * yscale;
                tg->UvOrigin.x = gi.PixOrigin.x * xscale;
                tg->UvOrigin.y = gi.PixOrigin.y * yscale;

                GFxTextureGlyphData *ptgd = gi.pFont->GetTextureGlyphData();
                tg->SetImageResource(pimageRes);
                ptgd->AddTextureGlyph(gi.GlyphIndex, *tg);
                ptgd->AddTexture(textureId, pimageRes);
            }
        }
    }
}

// FUNCTION: 0x00979F00 GPodBVector<GRectPacker::RectType,8>::add
template void GPodBVector<GRectPacker::RectType, 8>::add(const GRectPacker::RectType &);

// FUNCTION: 0x00979F50 std::ghash_set::add
template void GFxFontGlyphPacker::GlyphGeometryHashType::container::add<
    GTL::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey, UInt, GFxFontGlyphPacker::GlyphGeometryKey> >(
    const GTL::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey, UInt, GFxFontGlyphPacker::GlyphGeometryKey> &, size_t);

// Packs all glyphs, or with separate textures per font each run of one font's
// glyphs; returns the texture count.
// FUNCTION: 0x0097A630
UInt GFxFontGlyphPacker::packGlyphRects(GTL::garray<GlyphInfo> *volatile glyphs) // HACK(0x0097A630)
{
    UInt texIdx = 0;
    if (pFontPackParams->GetUseSeparateTextures())
    {
        GTL::garray<GlyphInfo> *list = glyphs;
        UInt start = 0;
        for (UInt i = 1; i < list->size(); ++i)
        {
            if ((*list)[i - 1].pFont != (*list)[i].pFont)
            {
                texIdx = packGlyphRects(list, start, i, texIdx);
                start = i;
            }
        }
        return packGlyphRects(list, start, UInt(list->size()), texIdx);
    }
    GTL::garray<GlyphInfo> *list = glyphs;
    return packGlyphRects(list, 0, UInt(list->size()), 0);
}

// FUNCTION: 0x0097A6E0 std::ghash_set::add<node_ref>
template void GFxFontGlyphPacker::GlyphGeometryHashType::container::add<
    GTL::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey, UInt, GFxFontGlyphPacker::GlyphGeometryKey>::node_ref>(
    const GTL::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey, UInt, GFxFontGlyphPacker::GlyphGeometryKey>::node_ref &,
    size_t);

// FUNCTION: 0x0097A8A0 std::ghash<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey,std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>,std::ghashset_cached_entry<GFxFontGlyphPacker::GlyphGeometryKey,GFxFontGlyphPacker::GlyphGeometryKey> >::add

// FUNCTION: 0x0097A8E0
void GFxFontGlyphPacker::generateGlyphInfo(GTL::garray<GlyphInfo> *glyphs, GFxFontResource *f)
{
    if (f->GetGlyphShapeCount())
    {
        GPtr<GFxTextureGlyphData> tgd = *new GFxTextureGlyphData(f->GetGlyphShapeCount(), false);
        tgd->SetTextureConfig(PackTextureConfig);
        f->SetTextureGlyphData(tgd);

        Float scale = Float(PackTextureConfig.NominalSize / 1536.0);
        UInt n = f->GetGlyphShapeCount();
        for (UInt i = 0; i < n; i++)
        {
            const GFxTextureGlyph &tg = tgd->GetTextureGlyph(i);
            if (tg.HasImageResource())
                continue;

            GFxShapeBase *shape = f->GetFont()->GetGlyphShape(i, 0);
            if (!shape)
                continue;

            GRectF bounds;
            shape->ComputeBound(&bounds);
            if (bounds.Width() > 0 && bounds.Height() > 0)
            {
                Float pad = (Float)PackTextureConfig.PadPixels;
                GlyphInfo gi;
                gi.PixBounds.Left = scale * bounds.Left - pad;
                gi.PixBounds.Top = scale * bounds.Top - pad;
                gi.PixBounds.Right = pad + scale * bounds.Right;
                gi.PixBounds.Bottom = scale * bounds.Bottom + pad;
                gi.PixOrigin.x = 0;
                gi.PixOrigin.y = 0;
                if (gi.PixBounds.Width() > 0 && gi.PixBounds.Height() > 0)
                {
                    gi.GlyphReuse = ~0U;
                    gi.TextureIdx = ~0U;
                    gi.pFont = f;
                    gi.GlyphIndex = i;
                    GlyphGeometryKey key(f, shape, shape->vf07());
                    const UInt *reuse = GlyphGeometryHash.get(key);
                    if (reuse)
                        gi.GlyphReuse = *reuse;
                    else
                        GlyphGeometryHash.add(key, (UInt)glyphs->size());
                    glyphs->push_back(gi);
                }
            }
            shape->Release();
        }
    }
}
