// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxShapeNoStyles.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxFontCacheManager.h"
// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GMatrix2D.h"
#include "gfx/GAtomic.h"
#include "TwoDimArrayCache/Entry.h" // verified class header (tools/adopt.py)

struct EntryArray
{
    int unk0;
    unsigned count;
};

struct EntryOwner
{
    EntryArray *entries;
    int arg0;
    unsigned count;
    char padC[16];
    int unk1C;
};

struct Cursor
{
    EntryOwner *owner;
    unsigned index;
    __forceinline Cursor(EntryOwner *o)
    {
        if (!o->entries)
        {
            owner = 0;
            index = 0;
            return;
        }
        unsigned n = o->entries->count;
        unsigned i = 0;
        int *p = (int *)((char *)o->entries + 8);
        do
        {
            if (*p != -2)
                break;
            ++i;
            p += 7;
        } while (i <= n);
        owner = o;
        index = i;
    }
    __forceinline bool valid()
    {
        return owner && owner->entries && index <= owner->entries->count;
    }
    __forceinline int *get()
    {
        return (int *)((char *)owner->entries + index * 28);
    }
    void Advance();
};

struct Context
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void setup(int);
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void draw(int, unsigned, int, int, int, int, void *);
};

struct ContextHolder
{
    char pad[20];
    Context *context;
};

struct Item
{
    int pad[2];
    EntryOwner *owner;
    void *parent;
};

struct State
{
    int *p;
    char flag;
};

// Draws entries in two passes using the associated rendering context.

struct Key
{
    unsigned a, b;
};

__forceinline unsigned GetHash(const Key &key)
{
    return (key.a >> 6) ^ key.b ^ key.a;
}

struct Value
{
    unsigned a, b, c, d;
};

struct Input
{
    Key *key;
    Value *value;
};

struct Entry
{
    unsigned next;
    Key key;
    Value value;
};

struct Table
{
    unsigned count, mask;
    Entry entries[1];
};

struct HashTable
{
    Table *table;
    void FUN_009733C0(unsigned);
    void FUN_00974270(Input *, unsigned);
};

// Inserts a key and value into the hash table.

typedef struct
{
    void FUN_00974AE0(int);
} Resource;

typedef struct
{
    void *next;
    void *prev;
    Resource *resource;
    void *owner;
} Node;

typedef struct
{
    char pad0[0x2c];
    Node *freeList;
    char pad30[0x9fc - 0x30];
    GLock lock;
    void FUN_00974D90(Node *);
} Owner;

// Releases a node's resource and moves owned nodes to the free list.

struct ScaleformOwner
{
    void FUN_00974E10(unsigned *param_1, unsigned param_2);
    void FUN_00974450(void *local, unsigned hash);
};

struct LocalPair
{
    unsigned *first;
    unsigned second;
};

struct Info
{
    unsigned flags;
    int b, c, d;
};

struct Obj
{
    virtual void v0();
    virtual void GetInfo(Info *out);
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
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31(int *p);
};

struct Holder
{
    Obj *obj;
    int unk4, unk8, unkC, unk10;
    bool flag;
    void Release();
    void Set(Obj *o);
};

// Replaces the held object; if it reports flags 0x60000, notifies it through
// slot 0x7c.

struct FUN_00977FE0_Context
{
    void FUN_00977F00(void *values, float *last);
    void FUN_00977FE0(float param1, float param2, float param3, float param4, float *param5);
};

// Copies the scalar arguments into a local block and forwards it.

// From src/ThirdParty_Scaleform/0x00972640_FUN_00972640.cpp
// FUNCTION: 0x00972640
void GFxFontCacheManagerImpl::Init(const GFxFontCacheManager::TextureConfig &config)
{
    Cache.Init(config.TextureWidth, config.TextureHeight, config.MaxNumTextures, config.MaxSlotHeight,
               config.SlotPadding, config.TexUpdWidth, config.TexUpdHeight);
}

// From src/ThirdParty_Scaleform/0x00972670_FUN_00972670.cpp
// FUNCTION: 0x00972670 GFxFontCacheManagerImpl::snapFontSizeToRamp
UInt GFxFontCacheManagerImpl::snapFontSizeToRamp(UInt fontSize) const
{
    fontSize = fontSize + ((fontSize + 3) >> 2);
    fontSize = (fontSize <= 255) ? FontSizeRamp[FontSizeMap[fontSize] + 1] : 255;
    return fontSize;
}

inline void GFxFontCacheManagerImpl::UnlockAllGlyphs()
{
    static UInt (GFxFontCacheManagerImpl::*volatile p)(UInt) const = &GFxFontCacheManagerImpl::snapFontSizeToRamp;
    (void)p;
}

// FUNCTION: 0x009726A0
bool GFxFontCacheManagerImpl::GlyphFits(const GRectF &boundsArg, UInt fontSizeArg, Float heightRatioArg,
                                        const GFxGlyphParam &aramArg, Float maxRasterScaleArg) const
{
    if (aramArg.BlurX || aramArg.BlurY || aramArg.Outline)
        return true;

    fontSizeArg = UInt(heightRatioArg * fontSizeArg + 0.5f);
    if (!aramArg.IsOptRead())
        fontSizeArg = snapFontSizeToRamp(fontSizeArg);

    UInt hVar =
        (UInt)ceilf(boundsArg.Bottom * fontSizeArg / 1024.0f) - (UInt)floorf(boundsArg.Top * fontSizeArg / 1024.0f) + 1;
    return hVar < GetTextureGlyphMaxHeight() * maxRasterScaleArg;
}

// FUNCTION: 0x009728A0
void GFxFontCacheManagerImpl::SetFauxItalicAngle(Float aArg)
{
    FauxItalicAngle = aArg;
    ItalicMtx = GMatrix2D::Shearing(0, -FauxItalicAngle);
}

// FUNCTION: 0x009733C0 std::ghash_set<std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey> >::set_raw_capacity

// The vector glyph cache (VectorGlyphCacheType): GetGlyphShape_NoLock adds and
// removes entries; adding instantiates the rest.
// FUNCTION: 0x00973660 std::ghash_set<std::ghash_node<GFxFontCacheManagerImpl::VectorGlyphKey,GFxFontCacheManagerImpl::VectorGlyphShape *,GFxFontCacheManagerImpl::VectorGlyphKey> >::set_raw_capacity
// FUNCTION: 0x00973C70 std::ghash_set<std::ghash_node<GFxFontCacheManagerImpl::VectorGlyphKey,GFxFontCacheManagerImpl::VectorGlyphShape *,GFxFontCacheManagerImpl::VectorGlyphKey> >::add<std::ghash_node<GFxFontCacheManagerImpl::VectorGlyphKey,GFxFontCacheManagerImpl::VectorGlyphShape *,GFxFontCacheManagerImpl::VectorGlyphKey> >
// FUNCTION: 0x00974450 std::ghash_set<std::ghash_node<GFxFontCacheManagerImpl::VectorGlyphKey,GFxFontCacheManagerImpl::VectorGlyphShape *,GFxFontCacheManagerImpl::VectorGlyphKey> >::add<std::ghash_node<GFxFontCacheManagerImpl::VectorGlyphKey,GFxFontCacheManagerImpl::VectorGlyphShape *,GFxFontCacheManagerImpl::VectorGlyphKey>::node_ref>
// FUNCTION: 0x00974E10 std::ghash<GFxFontCacheManagerImpl::VectorGlyphKey,GFxFontCacheManagerImpl::VectorGlyphShape *,GFxFontCacheManagerImpl::VectorGlyphKey>::add
template void GFxFontCacheManagerImpl::VectorGlyphCacheType::add(const GFxFontCacheManagerImpl::VectorGlyphKey &,
                                                                 GFxFontCacheManagerImpl::VectorGlyphShape *const &);

// FUNCTION: 0x009737B0 std::ghash_set<std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey>,std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey>::node_hashf,std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey>::node_althashf,std::ghashset_entry<std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey>,std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey>::node_hashf> >::find_index_core<GFxBatchPackageData::BatchInfoKey>

// FUNCTION: 0x00973830 find_index_core
template ptrdiff_t GFxFontCacheManagerImpl::VectorGlyphCacheType::container::find_index_core<
    GFxFontCacheManagerImpl::VectorGlyphKey>(const GFxFontCacheManagerImpl::VectorGlyphKey &, size_t) const;

// FUNCTION: 0x00974170
void GFxFontCacheManagerImpl::DisplayBatchPackage(GFxBatchPackage *bpArg, GFxDisplayContext &contextArg,
                                                  const Matrix &displayMatrixArg, const Cxform &cxArg)
{
    if (bpArg && bpArg->Owner == this && bpArg->Package)
    {
        GFxBatchPackageData *pdVar = bpArg->Package;

        if (pdVar->Batch.size() > 0)
        {
            GRenderer *rendererVar = contextArg.GetRenderer();
            rendererVar->SetCxform(cxArg);

            GRenderer::CacheProvider cacheProviderVar(&pdVar->BatchCache);

            for (UInt layerVar = 0; layerVar < 2; ++layerVar)
            {
                GFxBatchPackageData::BatchDescHash::iterator itVar = pdVar->BatchDesc.begin();
                UInt batchIndexVar;
                for (batchIndexVar = 0; itVar != pdVar->BatchDesc.end(); ++itVar)
                {
                    if (itVar->first.Layer == layerVar)
                    {
                        rendererVar->DrawBitmaps(&pdVar->Batch[0], (int)pdVar->Batch.size(), itVar->second.Index,
                                                 itVar->second.Count, itVar->second.pTexture, displayMatrixArg,
                                                 &cacheProviderVar);
                    }
                }
            }
        }
    }
}

// From src/ThirdParty_Scaleform/0x00974270_FUN_00974270.cpp
// FUNCTION: 0x00974270
void HashTable::FUN_00974270(Input *input, unsigned hash)
{
    if (!table)
        FUN_009733C0(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_009733C0(table->mask * 2 + 2);
    hash &= table->mask;
    ++table->count;
    Table *t = table;
    Entry *entry = &t->entries[hash];
    if (entry->next == 0xfffffffe)
    {
        Key key = *input->key;
        Value value = *input->value;
        *(volatile unsigned *)&entry->next = 0xffffffff;
        *(volatile unsigned *)&entry->key.b = key.b;
        entry->value = value;
        entry->key.a = key.a;
        return;
    }
    unsigned freeIndex = hash;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != 0xfffffffe);
    Entry *freeEntry = &t->entries[freeIndex];
    unsigned home = GetHash(entry->key) & t->mask;
    if (home == hash)
    {
        if (freeEntry)
        {
            freeEntry->next = entry->next;
            freeEntry->key = entry->key;
            freeEntry->value = entry->value;
        }
        entry->key = *input->key;
        entry->value = *input->value;
        *(volatile unsigned *)&entry->next = freeIndex;
    }
    else
    {
        home = GetHash(entry->key) & t->mask;
        Entry *prev = &t->entries[home];
        while (prev->next != hash)
            prev = &t->entries[prev->next];
        if (freeEntry)
        {
            freeEntry->next = entry->next;
            freeEntry->key = entry->key;
            freeEntry->value = entry->value;
        }
        prev->next = freeIndex;
        entry->key = *input->key;
        entry->value = *input->value;
        *(volatile unsigned *)&entry->next = 0xffffffff;
    }
}

// FUNCTION: 0x009747A0
static __declspec(noinline) bool GFx_ClipBitmapDesc(GFxBatchPackageData::BitmapDesc *bdArg,
                                                    const GRectF &visibleRectArg)
{
    GRectF clippedVar = bdArg->Coords;
    clippedVar.Intersect(visibleRectArg);
    if (clippedVar.IsEmpty())
    {
        bdArg->Coords = visibleRectArg;
        bdArg->Coords.Right = bdArg->Coords.Left;
        bdArg->Coords.Bottom = bdArg->Coords.Top;
        bdArg->TextureCoords.Right = bdArg->TextureCoords.Left;
        bdArg->TextureCoords.Bottom = bdArg->TextureCoords.Top;
        return false;
    }

    if (clippedVar != bdArg->Coords)
    {
        GRectF clippedTextureVar = bdArg->TextureCoords;

        if (bdArg->Coords.Left != clippedVar.Left)
            clippedTextureVar.Left = bdArg->TextureCoords.Left + (clippedVar.Left - bdArg->Coords.Left) *
                                                                     bdArg->TextureCoords.Width() /
                                                                     bdArg->Coords.Width();

        if (bdArg->Coords.Top != clippedVar.Top)
            clippedTextureVar.Top = bdArg->TextureCoords.Top + (clippedVar.Top - bdArg->Coords.Top) *
                                                                   bdArg->TextureCoords.Height() /
                                                                   bdArg->Coords.Height();

        if (bdArg->Coords.Right != clippedVar.Right)
            clippedTextureVar.Right = bdArg->TextureCoords.Right - (bdArg->Coords.Right - clippedVar.Right) *
                                                                       bdArg->TextureCoords.Width() /
                                                                       bdArg->Coords.Width();

        if (bdArg->Coords.Bottom != clippedVar.Bottom)
            clippedTextureVar.Bottom = bdArg->TextureCoords.Bottom - (bdArg->Coords.Bottom - clippedVar.Bottom) *
                                                                         bdArg->TextureCoords.Height() /
                                                                         bdArg->Coords.Height();

        bdArg->Coords = clippedVar;
        bdArg->TextureCoords = clippedTextureVar;
    }
    return true;
}

bool EmitCall(GFxBatchPackageData::BitmapDesc *bdArg, const GRectF &visibleRectArg)
{
    return GFx_ClipBitmapDesc(bdArg, visibleRectArg);
}

// FUNCTION: 0x00974D90
void GFxFontCacheManagerImpl::ReleaseBatchPackage(GFxBatchPackage *bpArg)
{
    GLock::Locker lockVar(&StateLock);
    if (bpArg)
    {
        if (bpArg->Owner != this)
        {
            delete bpArg->Package;
            bpArg->Package = 0;
        }
        else
        {
            delete bpArg->Package;
            BatchPackageQueue.Remove(bpArg);
            BatchPackageStorage.Free(bpArg);
        }
    }
}

// FUNCTION: 0x00974E70
void GFxFontCacheManagerImpl::InvalidateAll()
{
    GFxBatchPackage *bpVar = BatchPackageQueue.GetFirst();
    while (!BatchPackageQueue.IsNull(bpVar))
    {
        delete bpVar->Package;
        bpVar->Package = 0;
        bpVar = bpVar->pNext;
    }
#ifndef GFC_NO_GLYPH_CACHE
    Cache.RemoveAll();
#endif
    if (pRenderer && LockAllInFrame)
    {
        pRenderer->RemoveEventHandler(&FrameHandler);
        pRenderer = NULL;
    }
}

// FUNCTION: 0x00974FC0
void GFxFontCacheManagerImpl::setRenderer(GRenderer *renArg)
{
    if (pRenderer != renArg)
    {
        if (pRenderer)
            InvalidateAll();

        pRenderer = renArg;
        LockAllInFrame = false;

        GRenderer::RenderCaps capsVar;
        pRenderer->GetRenderCaps(&capsVar);
        if (capsVar.CapBits & (GRenderer::Cap_KeepVertexData | GRenderer::Cap_NoTexOverwrite))
        {
            LockAllInFrame = true;
            pRenderer->AddEventHandler(&FrameHandler);
        }
    }
}

// FUNCTION: 0x00975020
bool GFxFontCacheManagerImpl::VerifyBatchPackage(const GFxBatchPackage *bpArg, GFxDisplayContext &contextArg,
                                                 Float heightRatioArg)
{
    setRenderer(contextArg.GetRenderer());

    if (!bpArg || bpArg->Owner != this || !bpArg->Package || bpArg->Package->FailedGlyphs)
        return false;

#ifndef GFC_NO_GLYPH_CACHE

    const GFxBatchPackageData *bpdVar = bpArg->Package;

    UInt iVar;
    bool verifySizeVar = heightRatioArg != 0;
    for (iVar = 0; iVar < bpdVar->BatchVerifier.size(); ++iVar)
    {
        const GFxBatchPackageData::GlyphVerifier &gvVar = bpdVar->BatchVerifier[iVar];

        if (verifySizeVar && gvVar.pGlyph != 0)
        {
            UInt oldSizeVar = gvVar.GlyphParam.GetFontSize();
            if (oldSizeVar)
            {
                UInt newSizeVar = snapFontSizeToRamp(UInt(gvVar.FontSize * heightRatioArg + 0.5f));
                if (newSizeVar != oldSizeVar)
                    return false;
            }
        }
        if (gvVar.pGlyph && !Cache.VerifyGlyphAndSendBack(gvVar.GlyphParam, gvVar.pGlyph))
            return false;
    }
#else
    GUNUSED(heightRatioArg);
#endif

    return true;
}

// FUNCTION: 0x00975150
void GFxFontCacheManagerImpl::copyAndTransformShape(GFxShapeNoStyles *dstArg, const GFxShapeBase *srcArg,
                                                    GRectF *bboxArg, bool fauxBoldArg, bool fauxItalicArg)
{
    if (!srcArg)
        return;

    GFxPathPacker pathVar;
    Float fauxBoldWidthVar = FauxBoldRatio * 1024.0f;
    GPtr<GFxShapeNoStyles> fauxBoldShapeVar;
    if (fauxBoldArg)
    {
        fauxBoldShapeVar = *new GFxShapeNoStyles(ShapePageSize * 4);
        srcArg->MakeCompoundShape(&TmpShape1, 10.0f);
        TmpShape1.ScaleAndTranslate(1.0f, 1000.0f, 0.0f, 0.0f);
        Stroker.SetWidth(isOuterContourCW(TmpShape1) ? fauxBoldWidthVar : -fauxBoldWidthVar);
        Stroker.SetLineJoin(GStrokerTypes::MiterJoin);
        TmpShape2.RemoveAll();
        Stroker.GenerateContour(TmpShape1, -1, TmpShape2);
        UInt iVar, jVar;
        for (iVar = 0; iVar < TmpShape2.GetNumPaths(); ++iVar)
        {
            const GCompoundShape::SPath &path2Var = TmpShape2.GetPath(iVar);
            if (path2Var.GetNumVertices() > 2)
            {
                const GPointType &pVar = path2Var.GetVertex(0);
                pathVar.Reset();
                pathVar.SetFill0(1);
                pathVar.SetFill1(0);
                pathVar.SetMoveTo(SInt(pVar.x), SInt(pVar.y * 0.001f));
                for (jVar = 1; jVar < path2Var.GetNumVertices(); ++jVar)
                {
                    const GPointType &pVar = path2Var.GetVertex(jVar);
                    pathVar.LineToAbs(SInt(pVar.x), SInt(pVar.y * 0.001f));
                }
                fauxBoldShapeVar->AddPath(&pathVar);
            }
        }
        srcArg = fauxBoldShapeVar;
    }

    GPtr<GFxShapeBase::PathsIterator> pathsItVar = *srcArg->GetPathsIterator();
    GFxShapeBase::PathsIterator::StateInfo infoVar;

    GPointF p1Var, p2Var;

    while (pathsItVar->GetNext(&infoVar))
    {
        switch (infoVar.State)
        {
        case GFxShapeBase::PathsIterator::StateInfo::St_Setup: {
            Float axVar = infoVar.Setup.MoveX, ayVar = infoVar.Setup.MoveY;

            pathVar.Reset();
            pathVar.SetFill0(1);
            pathVar.SetFill1(0);

            p1Var.x = axVar;
            p1Var.y = ayVar;
            if (fauxItalicArg)
                p1Var = ItalicMtx.Transform(p1Var);
            pathVar.SetMoveTo(SInt(p1Var.x), SInt(p1Var.y));
        }
        break;
        case GFxShapeBase::PathsIterator::StateInfo::St_Edge:
            if (infoVar.Edge.Curve)
            {
                p1Var.x = infoVar.Edge.Cx;
                p1Var.y = infoVar.Edge.Cy;
                p2Var.x = infoVar.Edge.Ax;
                p2Var.y = infoVar.Edge.Ay;
                if (fauxItalicArg)
                {
                    p1Var = ItalicMtx.Transform(p1Var);
                    p2Var = ItalicMtx.Transform(p2Var);
                }
                pathVar.CurveToAbs(SInt(p1Var.x), SInt(p1Var.y), SInt(p2Var.x), SInt(p2Var.y));
            }
            else
            {
                p1Var.x = infoVar.Edge.Ax;
                p1Var.y = infoVar.Edge.Ay;
                if (fauxItalicArg)
                    p1Var = ItalicMtx.Transform(p1Var);
                pathVar.LineToAbs(SInt(p1Var.x), SInt(p1Var.y));
            }
            break;
        case GFxShapeBase::PathsIterator::StateInfo::St_NewPath:
        case GFxShapeBase::PathsIterator::StateInfo::St_NewShape:
            dstArg->AddPath(&pathVar);
            break;
        default:
            break;
        }
    }

    if (fauxBoldArg || fauxItalicArg)
    {
        dstArg->ComputeBound(bboxArg);
    }
}

inline bool GFxFontCacheManagerImpl::resolveTextureGlyph(GFxBatchPackageData::GlyphVerifier *gvArg,
                                                         const GFxGlyphParam &gpArg, bool canUseRasterArg,
                                                         const GFxShapeCharacterDef *shapeArg,
                                                         GFxDisplayContext &contextArg, bool canUseTgdArg)
{
    gvArg->GlyphParam = gpArg;
#ifndef GFC_NO_GLYPH_CACHE
    gvArg->pGlyph = 0;
#else
    GUNUSED(canUseRasterArg);
#endif
    gvArg->pTexture = 0;
    gvArg->TextureWidth = 0;
    gvArg->TextureHeight = 0;
    GFxTextureGlyphData *tgDataVar = 0;

    if (canUseTgdArg || shapeArg == 0)
        tgDataVar = gpArg.pFont->GetTextureGlyphData();

    if (tgDataVar)
    {
#ifndef GFC_NO_GLYPH_CACHE
        gvArg->FontSize = 0;
        gvArg->GlyphScale = 256;
#endif
        const GFxTextureGlyph &tgVar = tgDataVar->GetTextureGlyph(gpArg.GlyphIndex);
        GImageInfoBase *imageVar = tgVar.GetImageInfo(gpArg.pFont->GetBinding());
        if (imageVar)
        {
            gvArg->pTexture = imageVar->GetTexture(contextArg.GetRenderer());
            gvArg->TextureWidth = (UInt16)imageVar->GetWidth();
            gvArg->TextureHeight = (UInt16)imageVar->GetHeight();
        }
    }
#ifndef GFC_NO_GLYPH_CACHE
    else
    {
        gvArg->pGlyph = Cache.GetGlyph(contextArg.GetRenderer(), gpArg, canUseRasterArg, shapeArg, gvArg->FontSize,
                                       contextArg.pLog);
        if (gvArg->pGlyph)
        {
            gvArg->pTexture = Cache.GetGlyphTexture(gvArg->pGlyph);
            GFxGlyphRasterCache::LockGlyph(gvArg->pGlyph);
        }
        else
        {
            if (shapeArg != 0 && contextArg.pLog && RasterCacheWarning)
                contextArg.pLog->LogWarning("Warning: Increase raster glyph cache capacity - TextureConfig.\n");
            RasterCacheWarning = false;
            return false;
        }
    }
#endif
    return true;
}

// Collects glyph textures and builds clipped bitmap batches for text and shadows.
// FUNCTION: 0x00975B90
void GFxFontCacheManagerImpl::fillBatchPackage(GFxBatchPackageData *pdArg,
                                               const GFxTextLineBuffer::Iterator &linesIterArg,
                                               GFxDisplayContext &contextArg, const GPointF &lnOffsetArg,
                                               GFxLineBufferGeometry *geomArg,
                                               const GFxTextFieldParam &textFieldParamArg, UInt numGlyphsInBatchArg)
{

#ifdef GFC_NO_GLYPH_CACHE
    GUNUSED(geomArg);
#endif
    GFxFontResource *prevFontVar = NULL;

    if (textFieldParamArg.ShadowColor != 0)
        numGlyphsInBatchArg *= 2;

    pdArg->BatchVerifier.resize(0);
    pdArg->BatchVerifier.reserve(numGlyphsInBatchArg);

    pdArg->VectorRenderingRequired = false;
    pdArg->FailedGlyphs = false;

#ifndef GFC_NO_GLYPH_CACHE
    Matrix globalMatrixDirVar;
    Matrix globalMatrixInvVar;
    if (textFieldParamArg.TextParam.IsOptRead())
    {
        globalMatrixDirVar = geomArg->SourceTextMatrix;
        globalMatrixDirVar.Append(contextArg.ViewportMatrix);
        globalMatrixInvVar = globalMatrixDirVar;
        globalMatrixInvVar.Invert();
    }

    bool freeRotationVar = geomArg->SourceTextMatrix.IsFreeRotation();
#endif

    UInt pass;
    enum
    {
        PassShadow = 0,
        PassText = 1
    };
    UInt firstPass = PassText;
    UInt lastPass = PassText;

    if (textFieldParamArg.ShadowColor != 0)
    {
        firstPass = PassShadow;
        if (textFieldParamArg.ShadowParam.IsKnockOut() || textFieldParamArg.ShadowParam.IsHiddenObject())
        {
            lastPass = PassShadow;
        }
    }

    geomArg->BlurX = 0;
    geomArg->BlurY = 0;
    UInt layerVar;

    GFxTextLineBuffer::Iterator linesItVar;
    for (pass = firstPass; pass <= lastPass; ++pass)
    {

        layerVar = firstPass;
#ifndef GFC_NO_GLYPH_CACHE
        const GFxGlyphParam &textParamVar =
            (pass == PassText) ? textFieldParamArg.TextParam : textFieldParamArg.ShadowParam;

        if (Cache.GetMaxNumTextures() > 1)
            layerVar = pass;
#endif

        for (linesItVar = linesIterArg; linesItVar.IsVisible(); ++linesItVar)
        {
            GFxTextLineBuffer::Line &lineVar = *linesItVar;
            GFxTextLineBuffer::GlyphIterator glyphItVar = lineVar.Begin();
            for (; !glyphItVar.IsFinished(); ++glyphItVar)
            {
                GFxTextLineBuffer::GlyphEntry &glyphVar = glyphItVar.GetGlyph();

                if (pass == PassShadow)
                    glyphVar.ClearShadowInBatch();

                if (glyphVar.GetIndex() == ~0u)
                {
                    pdArg->VectorRenderingRequired = true;
                    continue;
                }

                if (glyphVar.IsCharInvisible())
                    continue;

                if (!glyphVar.IsInBatch() && pass == PassText)
                {
                    pdArg->VectorRenderingRequired = true;
                    continue;
                }

                GFxFontResource *resolvedFontVar = glyphItVar.GetFont();
                GASSERT(resolvedFontVar);

                if (resolvedFontVar != prevFontVar)
                {

                    prevFontVar = resolvedFontVar;
                    if (!KnownFonts.get(resolvedFontVar))
                    {
                        KnownFonts.add(resolvedFontVar);
                        resolvedFontVar->AddDisposeHandler(&FontDisposer);
                    }
                }

                GFxGlyphParam glyphParamVar;

                glyphParamVar.Clear();
                glyphParamVar.pFont = resolvedFontVar;
                glyphParamVar.GlyphIndex = UInt16(glyphVar.GetIndex());

                GFxBatchPackageData::GlyphVerifier gvVar;
                GPtr<GFxShapeNoStyles> shape;
                bool canUseRasterVar = false;

#ifndef GFC_NO_GLYPH_CACHE
                Float screenFontSizeVar = geomArg->HeightRatio * glyphVar.GetFontSize();
                if (screenFontSizeVar < 1)
                    screenFontSizeVar = 1;
                UInt snappedFontSizeVar = UInt(screenFontSizeVar + 0.5f);

                if (glyphParamVar.pFont->GetTextureGlyphData() == 0)
                {
                    canUseRasterVar =
                        textParamVar.IsOptRead() && textParamVar.GetBlurX() == 0 && textParamVar.GetBlurY() == 0 &&
                        pass == PassText &&
                        glyphParamVar.pFont->IsHintedRasterGlyph(glyphParamVar.GlyphIndex, glyphParamVar.FontSize);

                    GFxShapeCharacterDef *result =
                        GetGlyphShape_NoLock(glyphParamVar.pFont, glyphParamVar.GlyphIndex,
                                             (textParamVar.IsOptRead() && pass == PassText) ? snappedFontSizeVar : 0,
                                             glyphItVar.IsFauxBold(), glyphItVar.IsFauxItalic(), contextArg.pLog);
                    shape.GetRawRef() = reinterpret_cast<GFxShapeNoStyles *>(result);
                }

                if (shape)
                {
                    GRectF boundsVar;
                    const GFxShapeNoStyles *glyphShape = shape.GetPtr();
                    if (glyphShape->Flags2C & GFxShapeBase::Flags_ValidBounds)
                        boundsVar = glyphShape->Bound;
                    else
                        resolvedFontVar->GetGlyphBounds(glyphVar.GetIndex(), &boundsVar);

                    if (!textParamVar.IsOptRead())
                        snappedFontSizeVar = snapFontSizeToRamp(snappedFontSizeVar);

                    Float outlineVar = textParamVar.GetOutline() * screenFontSizeVar * GFx_OutlineRatio;
                    Float blurXVar = textParamVar.GetBlurX() + outlineVar;
                    Float blurYVar = textParamVar.GetBlurY() + outlineVar;
                    if (blurXVar > geomArg->BlurX)
                        geomArg->BlurX = blurXVar;
                    if (blurYVar > geomArg->BlurY)
                        geomArg->BlurY = blurYVar;

                    Cache.CalcGlyphParam(screenFontSizeVar, snappedFontSizeVar, geomArg->HeightRatio,
                                         boundsVar.Bottom - boundsVar.Top, textParamVar, &glyphParamVar,
                                         &gvVar.FontSize, &gvVar.GlyphScale);

                    if (textParamVar.IsOptRead() && glyphShape->unk2D == 0 && !canUseRasterVar &&
                        textParamVar.BlurX == 0)
                    {
                        Float glyphWidthVar = (boundsVar.Right - boundsVar.Left) * glyphParamVar.FontSize / 1024.0f;
                        if (3 * glyphWidthVar < Cache.GetMaxGlyphHeight())
                        {
                            glyphParamVar.SetStretch(true);
                        }
                    }
                }
                else
                {
                    glyphParamVar.SetFontSize(snappedFontSizeVar);
                    glyphParamVar.Flags = textParamVar.Flags;
                    gvVar.FontSize = UInt16(snappedFontSizeVar * SubpixelSizeScale);
                    gvVar.GlyphScale = 256;
                }
#endif

                glyphParamVar.SetFauxBold(glyphItVar.IsFauxBold());
                glyphParamVar.SetFauxItalic(glyphItVar.IsFauxItalic());
                if (!resolveTextureGlyph(&gvVar, glyphParamVar, canUseRasterVar,
                                         reinterpret_cast<const GFxShapeCharacterDef *>(shape.GetPtr()), contextArg,
                                         true))
                    pdArg->FailedGlyphs = true;

                if (gvVar.pTexture)
                {
                    if (pass == PassShadow)
                        glyphVar.SetShadowInBatch();

                    pdArg->BatchVerifier.push_back(gvVar);

                    GFxBatchPackageData::BatchInfoKey bikVar(gvVar.pTexture, layerVar);
                    GFxBatchPackageData::BatchInfo *biVar = pdArg->BatchDesc.get(bikVar);
                    if (biVar == NULL)
                    {

                        GFxBatchPackageData::BatchInfo biPtrVar;
                        biPtrVar.Clear();
                        biPtrVar.pTexture = bikVar.pTexture;
                        biPtrVar.ImageUseCount = 1;
                        pdArg->BatchDesc.add(bikVar, biPtrVar);
                    }
                    else
                        ++biVar->ImageUseCount;
                }
                else
                {
                    if (pass == PassText)
                        glyphVar.ClearInBatch();

                    pdArg->VectorRenderingRequired = true;
                    geomArg->SetCheckPreciseScale();
                }
            }
        }
    }

    GFxBatchPackageData::BatchDescHash::iterator itVar = pdArg->BatchDesc.begin();
    UInt batchIndexVar;
    for (batchIndexVar = 0; itVar != pdArg->BatchDesc.end(); ++itVar)
    {
        itVar->second.Index = batchIndexVar;
        batchIndexVar += itVar->second.ImageUseCount;
    }

    pdArg->Batch.resize(0);
    pdArg->Batch.resize(pdArg->BatchVerifier.size());

    UInt gvIdxVar = 0;
    for (pass = firstPass; pass <= lastPass; ++pass)
    {
        layerVar = firstPass;

        GRectF visibleRectVar = geomArg->VisibleRect;
        if (pass == PassShadow && textFieldParamArg.ShadowColor.GetAlpha() != 0)
        {

            visibleRectVar.Left -= geomArg->BlurX * 20;
            visibleRectVar.Top -= geomArg->BlurY * 20;
            visibleRectVar.Right += geomArg->BlurX * 20;
            visibleRectVar.Bottom += geomArg->BlurY * 20;
            visibleRectVar.Left += (Float)textFieldParamArg.ShadowOffsetX;
            visibleRectVar.Top += (Float)textFieldParamArg.ShadowOffsetY;
            visibleRectVar.Right += (Float)textFieldParamArg.ShadowOffsetX;
            visibleRectVar.Bottom += (Float)textFieldParamArg.ShadowOffsetY;
        }

#ifndef GFC_NO_GLYPH_CACHE
        const GFxGlyphParam &textParamVar =
            (pass == PassText) ? textFieldParamArg.TextParam : textFieldParamArg.ShadowParam;

        if (Cache.GetMaxNumTextures() > 1)
            layerVar = pass;
#endif

        for (linesItVar = linesIterArg; linesItVar.IsVisible(); ++linesItVar)
        {
            GFxTextLineBuffer::Line &lineVar = *linesItVar;
            GPointF offsetVar = lineVar.GetOffset();

            offsetVar += lnOffsetArg;
            offsetVar.x -= Float(geomArg->HScrollOffset);
            offsetVar.y += lineVar.GetBaseLineOffset();
            SInt advanceVar = 0;

#ifndef GFC_NO_GLYPH_CACHE
            if (textParamVar.IsOptRead())
            {
                offsetVar = globalMatrixDirVar.Transform(offsetVar);
                offsetVar.x = floorf(offsetVar.x + 0.5f);
                offsetVar.y = floorf(offsetVar.y + 0.5f);
                offsetVar = globalMatrixInvVar.Transform(offsetVar);
            }
#endif
            GFxTextLineBuffer::GlyphIterator glyphItVar = lineVar.Begin(linesItVar.GetHighlighter());
            for (; !glyphItVar.IsFinished(); ++glyphItVar, offsetVar.x += advanceVar)
            {
                GFxTextLineBuffer::GlyphEntry &glyphVar = glyphItVar.GetGlyph();
                advanceVar = glyphVar.GetAdvance();

                if (glyphVar.GetIndex() == ~0u)
                {
                    pdArg->VectorRenderingRequired = true;
                    continue;
                }

                if (glyphVar.IsCharInvisible())
                    continue;

                if (pass == PassShadow)
                {
                    if (!glyphVar.IsShadowInBatch())
                        continue;
                }
                else
                {
                    if (!glyphVar.IsInBatch())
                    {
                        pdArg->VectorRenderingRequired = true;
                        continue;
                    }
                }

                GFxBatchPackageData::GlyphVerifier &gvVar = pdArg->BatchVerifier[gvIdxVar++];

                GFxBatchPackageData::BatchInfoKey bikVar(gvVar.pTexture, layerVar);
                GFxBatchPackageData::BatchInfo *biVar = pdArg->BatchDesc.get(bikVar);
                GASSERT(biVar != NULL);

                GFxBatchPackageData::BitmapDesc &bdVar = pdArg->Batch[biVar->Index + biVar->Count];
                Float scaleVar;

#ifndef GFC_NO_GLYPH_CACHE
                bool snapXVar = false;
                if (gvVar.pGlyph)
                {
                    if (!LockAllInFrame)
                        Cache.UnlockGlyph(gvVar.pGlyph);

                    const GPoint<SInt16> &oVar = gvVar.pGlyph->Origin;
                    const GFxGlyphRect &rVar = gvVar.pGlyph->Rect;

                    bdVar.TextureCoords.Left = (rVar.x + 1) * Cache.GetScaleU();
                    bdVar.TextureCoords.Top = (rVar.y + 1) * Cache.GetScaleV();
                    bdVar.TextureCoords.Right = bdVar.TextureCoords.Left + (rVar.w - 2) * Cache.GetScaleU();
                    bdVar.TextureCoords.Bottom = bdVar.TextureCoords.Top + (rVar.h - 2) * Cache.GetScaleV();

                    UInt stretchVar = gvVar.GlyphParam.GetStretch();
                    bdVar.Coords.Left = (rVar.x + 1 - oVar.x) * 20.0f / stretchVar;
                    bdVar.Coords.Top = (rVar.y + 1 - oVar.y) * 20.0f;
                    bdVar.Coords.Right = bdVar.Coords.Left + (rVar.w - 2) * 20.0f / stretchVar;
                    bdVar.Coords.Bottom = bdVar.Coords.Top + (rVar.h - 2) * 20.0f;
                    snapXVar = stretchVar == 1 && !freeRotationVar && gvVar.GlyphParam.BlurX == 0;

                    if (gvVar.GlyphParam.IsOptRead())
                    {
                        scaleVar = 1.0f / (Float(gvVar.GlyphScale) * geomArg->HeightRatio / 256.0f);
                    }
                    else
                    {
                        scaleVar = Float(glyphVar.GetFontSize() * SubpixelSizeScale) / Float(gvVar.FontSize);
                        snapXVar = false;
                    }

                    bdVar.Coords.Left *= scaleVar;
                    bdVar.Coords.Top *= scaleVar;
                    bdVar.Coords.Right *= scaleVar;
                    bdVar.Coords.Bottom *= scaleVar;

                    if (pass == PassShadow)
                    {
                        bdVar.Coords.Left += (Float)textFieldParamArg.ShadowOffsetX;
                        bdVar.Coords.Top += (Float)textFieldParamArg.ShadowOffsetY;
                        bdVar.Coords.Right += (Float)textFieldParamArg.ShadowOffsetX;
                        bdVar.Coords.Bottom += (Float)textFieldParamArg.ShadowOffsetY;
                    }
                    gvVar.FontSize = (UInt16)glyphVar.GetFontSize();
                }
                else
#endif
                {
                    const GFxTextureGlyphData *gdVar = gvVar.GlyphParam.pFont->GetTextureGlyphData();
                    const GFxTextureGlyph &tgVar = gdVar->GetTextureGlyph(glyphVar.GetIndex());

                    scaleVar = PixelsToTwips(glyphVar.GetFontSize()) / 1024.0f;
                    Float textureXScaleVar = gdVar->GetTextureGlyphScale() * scaleVar * gvVar.TextureWidth;
                    Float textureYScaleVar = gdVar->GetTextureGlyphScale() * scaleVar * gvVar.TextureHeight;
                    bdVar.Coords = tgVar.UvBounds;
                    bdVar.TextureCoords = tgVar.UvBounds;
                    bdVar.Coords -= tgVar.UvOrigin;
                    bdVar.Coords.Left *= textureXScaleVar;
                    bdVar.Coords.Top *= textureYScaleVar;
                    bdVar.Coords.Right *= textureXScaleVar;
                    bdVar.Coords.Bottom *= textureYScaleVar;
                }

                GPointF pVar(offsetVar);
#ifndef GFC_NO_GLYPH_CACHE
                if (snapXVar)
                {
                    pVar = globalMatrixDirVar.Transform(pVar);
                    pVar.x = floorf(pVar.x + 0.5f);
                    pVar = globalMatrixInvVar.Transform(pVar);
                }
#endif
                bdVar.Coords += pVar;
                bdVar.Color = (pass == PassText) ? glyphItVar.GetColor() : textFieldParamArg.ShadowColor;

                if (pass == PassText)
                {
                    GFx_ClipBitmapDesc(&bdVar, visibleRectVar);
                }
                else
                {
                    GFxBatchPackageData::BitmapDesc tmpVar = bdVar;
                    GFx_ClipBitmapDesc(&tmpVar, geomArg->VisibleRect);
                    if (tmpVar.Coords.Width() * 2 > bdVar.Coords.Width())
                    {
                        GFx_ClipBitmapDesc(&bdVar, visibleRectVar);
                    }
                    else
                    {
                        bdVar.Coords = geomArg->VisibleRect;
                        bdVar.Coords.Right = bdVar.Coords.Left;
                        bdVar.Coords.Bottom = bdVar.Coords.Top;
                        bdVar.TextureCoords.Right = bdVar.TextureCoords.Left;
                        bdVar.TextureCoords.Bottom = bdVar.TextureCoords.Top;
                    }
                }
                biVar->Count++;
            }
        }
    }
}

// FUNCTION: 0x00977660
GFxShapeCharacterDef *GFxFontCacheManagerImpl::GetGlyphShape(GFxFontResource *fontArg, UInt indexArg, UInt sizeArg,
                                                             bool fauxBoldArg, bool fauxItalicArg, GFxLog *logArg)
{

    GLock::Locker guardVar(&StateLock);
    return GetGlyphShape_NoLock(fontArg, indexArg, sizeArg, fauxBoldArg, fauxItalicArg, logArg);
}

// FUNCTION: 0x009776B0
GFxFontCacheManagerImpl::~GFxFontCacheManagerImpl()
{
    RemoveAll();
}

// FUNCTION: 0x00977740
GFxBatchPackage *GFxFontCacheManagerImpl::CreateBatchPackage(GFxBatchPackage *bpArg,
                                                             const GFxTextLineBuffer::Iterator &linesItArg,
                                                             GFxDisplayContext &contextArg, const GPointF &lnOffsetArg,
                                                             GFxLineBufferGeometry *geomArg,
                                                             const GFxTextFieldParam &aramArg, UInt numGlyphsInBatchArg)
{
    GLock::Locker lockVar(&StateLock);
    setRenderer(contextArg.GetRenderer());

    if (bpArg && bpArg->Owner == this)
    {

        if (bpArg->Package)
            if (numGlyphsInBatchArg)
                bpArg->Package->RemoveAll();
            else
                bpArg->Package = new GFxBatchPackageData;
    }
    else
    {
        if (bpArg)
            delete bpArg->Package;

        bpArg = BatchPackageStorage.Allocate();
        bpArg->Owner = this;
        bpArg->Package = new GFxBatchPackageData;
        BatchPackageQueue.PushBack(bpArg);
    }

    fillBatchPackage(bpArg->Package, linesItArg, contextArg, lnOffsetArg, geomArg, aramArg, numGlyphsInBatchArg);
#ifndef GFC_NO_GLYPH_CACHE
    Cache.UpdateTextures(contextArg.GetRenderer());
#endif
    return bpArg;
}
