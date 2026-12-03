// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GFxShapeCharacterDef.h"

GFxFontCacheManager::GFxFontCacheManager(bool enableDynamicCacheArg)
    : GFxState(State_FontCacheManager), DynamicCacheEnabled(enableDynamicCacheArg), MaxRasterScale(1),
      MaxVectorCacheSize(512), FauxItalicAngle(0.28f), FauxBoldRatio(0.045f), pCache(new GFxFontCacheManagerImpl())
{
    SetTextureConfig(TextureConfig());
}

GFxFontCacheManager::GFxFontCacheManager(const TextureConfig &configArg, bool enableDynamicCacheArg)
    : GFxState(State_FontCacheManager), DynamicCacheEnabled(enableDynamicCacheArg), MaxRasterScale(1),
      MaxVectorCacheSize(512), FauxItalicAngle(0.3f), FauxBoldRatio(0.055f), pCache(new GFxFontCacheManagerImpl())
{
    SetTextureConfig(configArg);
}

GFxFontCacheManager::~GFxFontCacheManager()
{
    delete pCache;
}

void GFxFontCacheManager::SetTextureConfig(const TextureConfig &configArg)
{
    CacheTextureConfig = configArg;
    pCache->Init(configArg);
    pCache->SetMaxVectorCacheSize(MaxVectorCacheSize);
    pCache->SetFauxItalicAngle(FauxItalicAngle);
    pCache->SetFauxBoldRatio(FauxBoldRatio);
}

void GFxFontCacheManager::SetMaxVectorCacheSize(UInt nArg)
{
    pCache->SetMaxVectorCacheSize(MaxVectorCacheSize = nArg);
}

void GFxFontCacheManager::SetFauxItalicAngle(Float aArg)
{
    pCache->SetFauxItalicAngle(FauxItalicAngle = aArg);
}

void GFxFontCacheManager::SetFauxBoldRatio(Float rArg)
{
    pCache->SetFauxBoldRatio(FauxBoldRatio = rArg);
}

void GFxFontCacheManager::InitTextures(GRenderer *renArg)
{
    pCache->InitTextures(renArg);
}

#ifndef GFC_NO_GLYPH_CACHE

UInt GFxFontCacheManagerImpl::FontSizeRamp[] = {0,  0,  2,  4,  6,  8,  12,  16,  18,  22,  26,  32,  36,  40, 45,
                                                50, 56, 64, 72, 80, 90, 108, 128, 147, 168, 194, 222, 256, 0};

#endif
// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GAtomic.h"
#include "gfx/GMemory.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)


struct GFxRenderer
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
    virtual void f9();
    virtual void f10(int);
    virtual void f11();
};

struct ContextData
{
    char pad[0x14];
    GFxRenderer *renderer;
};

struct Context
{
    ContextData *data;
    char pad[0x18];
    int unk1C;
};

struct ButtonRecord
{
    char pad[0x44];
    unsigned char flags;
    char pad2[3];
};

struct ButtonDef
{
    char pad[0x14];
    ButtonRecord *records;
    unsigned count;
};

struct CharacterData
{
    char pad[0x1c];
    int unk1C;
};

struct GFxButtonCharacter
{
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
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
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
    virtual void f48();
    virtual void f49();
    virtual void f50();
    virtual void f51();
    virtual void f52();
    virtual void f53();
    virtual void f54();
    virtual void f55();
    virtual void f56();
    virtual void f57();
    virtual void f58();
    char pad[0x70];
    CharacterData *unk74;
    char pad78[0x20];
    ButtonDef *unk98;
    char pad9c[4];
    GFxCharacter **unkA0;
    char padA4[0x10];
    int unkB4;
    void Display(Context *);
};

// Displays active button characters using the context.

class GFxButtonCharacterDef
{
  public:
    ~GFxButtonCharacterDef();
    GFxButtonCharacterDef *vfunction1(unsigned char flags);
};

void __fastcall FUN_009DCFB0(void *param_1);

struct Node
{
    Node *prev;
    Node *next;
    char pad8[7];
    unsigned char flags;
};

struct Holder
{
    char pad0[0x14];
    bool enabled;
    bool flag15;
    bool flag16;
    char pad17;
    int unk18;
    int counter;
    char pad20[0x764 - 0x20];
    char sub764[0x8fc - 0x764];
    Node listHead;
    char pad90c[0x9fc - 0x90c];
    GLock lock;
};

// Decrements a countdown under the lock; when it hits zero, clears bit 7 of
// every list node and refreshes.

// best attempt, score 4 (0 = match), Claude Haiku (subscription): Score 4: 0 of
// 87 bytes differ, so the bytes match. The only remaining item is a name check:
// the callee at 0x00972640 has no name in the address library (library name is
// empty), and the checker's names_agree in tools/daocheck.py takes the first
// FUN_<8 hex> component of the qualified name, so the member
// FUN_009728A0::FUN_00972640 is compared as FUN_009728A0 and reported WRONG.
// Declaring it as a free function fails (MSVC rejects __thiscall on free
// functions; the call sets ecx = object, pushes one stack argument, ret 4).
// Ideas not kept: a stand-in base or cast to Owner to put the name outside
// FUN_009728A0 (would be a made-up class, not used). Suspected truth:
// 0x00972640 is a __thiscall method of the class of the object at this+0x4c
// (FUN_009728A0 per the Init callee's class). Tool issue for the coordinator:
// names_agree should compare the last component (or the last FUN_ token) of a
// qualified name. Structure: block copy of 7 dwords to +0x14 (struct assign),
// obj->+0x9d8 = this->+0x3c, obj->Init(this->+0x40), obj->+0x9e0 = this->+0x44,
// then this->+0x48 stored to obj->+0x18 and +0x1c. Candidate in candidate.cpp
// matches the bytes exactly.

struct Block28
{
    int v[7];
};

class FUN_009728A0
{
  public:
    char pad0[0x18];
    int unk18;
    int unk1C;
    char pad1[0x9d8 - 0x20];
    int unk9D8;
    char pad2[0x9e0 - 0x9dc];
    float unk9E0;
    void Init(float value);
    void FUN_00972640(int p);
};

class Owner
{
  public:
    char pad0[0x14];
    Block28 block14;
    char pad1[0x3c - 0x14 - sizeof(Block28)];
    int unk3C;
    float unk40;
    float unk44;
    int unk48;
    FUN_009728A0 *obj4C;
    void FUN_00972E80(int p);
};

struct Key
{
    unsigned a;
    unsigned short b;
    unsigned char c, d;
};

struct Entry
{
    int next;
    Key key;
    int value;
};

struct Table
{
    int count;
    unsigned mask;
    Entry entries[1];
};

__forceinline unsigned Hash(const Key &k)
{
    return k.d ^ k.c ^ k.b ^ (k.a >> 6) ^ k.a;
}

// Removes a key from a chained hash table.

struct Receiver
{
    int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    unsigned char unk30;
    Receiver *FUN_009DC4A0(Receiver *, void *, void *);
};

struct FUN_00973DE0_Type
{
    int unk00, unk04, unk08;
    int unk0C, unk10, unk14;
    volatile int unk18, unk1C, unk20, unk24, unk28, unk2C;
    int unk30, unk34, unk38;
    volatile unsigned char unk3C;
    int unk40, unk44, unk48, unk4C, unk50, unk54, unk58;
    void FUN_009B0550();
    FUN_00973DE0_Type(int first, int count, int value, Receiver *source, void *arg);
};

// Initializes a range and copies the supplied state.

GFxFontCacheManagerImpl::~GFxFontCacheManagerImpl()
{
    RemoveAll();
}

void GFxFontCacheManagerImpl::RemoveAll()
{
    GLock::Locker lockVar(&StateLock);
    InvalidateAll();
    BatchPackageQueue.RemoveAll();
    BatchPackageStorage.FreeAll();
    FontSetType::iterator itVar = KnownFonts.begin();
    for (; itVar != KnownFonts.end(); ++itVar)
    {
        (*itVar)->RemoveDisposeHandler(&FontDisposer);
    }
    KnownFonts.clear();
    VectorGlyphShape *shVar = VectorGlyphShapeList.GetFirst();
    while (!VectorGlyphShapeList.IsNull(shVar))
    {
        shVar->pShape->Release();
        shVar = shVar->pNext;
    }
    VectorGlyphShapeStorage.FreeAll();
    VectorGlyphCache.clear();
}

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

void GFxFontCacheManagerImpl::Init(const GFxFontCacheManager::TextureConfig &configArg)
{
#ifndef GFC_NO_GLYPH_CACHE
    Cache.Init(configArg.TextureWidth, configArg.TextureHeight, configArg.MaxNumTextures, configArg.MaxSlotHeight,
               configArg.SlotPadding, configArg.TexUpdWidth, configArg.TexUpdHeight);
#else
    GUNUSED(configArg);
#endif
}

void GFxFontCacheManagerImpl::SetFauxItalicAngle(Float aArg)
{
    FauxItalicAngle = aArg;
    ItalicMtx = GMatrix2D::Shearing(0, -FauxItalicAngle);
}

inline UInt GFxFontCacheManagerImpl::snapFontSizeToRamp(UInt fontSizeArg) const
{
#ifndef GFC_NO_GLYPH_CACHE
    fontSizeArg = fontSizeArg + ((fontSizeArg + 3) >> 2);
    fontSizeArg = (fontSizeArg <= 255) ? FontSizeRamp[FontSizeMap[fontSizeArg] + 1] : 255;
#endif
    return fontSizeArg;
}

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

// The function below uses the older SDK shape layout (GFxShapeCharacterDef /
// GFxConstShapeNoStyles); the exe uses GFxShapeBase and its derived classes.
// Kept for reference, not compiled.
#if 0
static bool GFx_ClipBitmapDesc(GFxBatchPackageData::BitmapDesc* bdArg,
const GRectF& visibleRectArg)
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
        clippedTextureVar.Left = bdArg->TextureCoords.Left +
        (clippedVar.Left - bdArg->Coords.Left) *
        bdArg->TextureCoords.Width() /
        bdArg->Coords.Width();

        if (bdArg->Coords.Top != clippedVar.Top)
        clippedTextureVar.Top = bdArg->TextureCoords.Top +
        (clippedVar.Top - bdArg->Coords.Top) *
        bdArg->TextureCoords.Height() /
        bdArg->Coords.Height();

        if (bdArg->Coords.Right != clippedVar.Right)
        clippedTextureVar.Right = bdArg->TextureCoords.Right -
        (bdArg->Coords.Right - clippedVar.Right) *
        bdArg->TextureCoords.Width() /
        bdArg->Coords.Width();

        if (bdArg->Coords.Bottom != clippedVar.Bottom)
        clippedTextureVar.Bottom = bdArg->TextureCoords.Bottom -
        (bdArg->Coords.Bottom - clippedVar.Bottom) *
        bdArg->TextureCoords.Height() /
        bdArg->Coords.Height();
        bdArg->Coords = clippedVar;
        bdArg->TextureCoords = clippedTextureVar;
    }
    return true;
}

void GFxFontCacheManagerImpl::fillBatchPackage(GFxBatchPackageData* pdArg,
const GFxTextLineBuffer::Iterator& linesIterArg,
GFxDisplayContext &contextArg,
const GPointF& lnOffsetArg,
GFxLineBufferGeometry* geomArg,
const GFxTextFieldParam& textFieldParamArg,
UInt numGlyphsInBatchArg)
{

#ifdef GFC_NO_GLYPH_CACHE
    GUNUSED(geomArg);
#endif
    GFxFontResource* prevFontVar = NULL;
    GFxResourceBindData fontDataVar;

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

    UInt assVar;
    enum { PassShadow = 0, PassText = 1 };
    UInt assStartVar = PassText;
    UInt assEndVar = PassText;

    if (textFieldParamArg.ShadowColor != 0)
    {
        assStartVar = PassShadow;
        if (textFieldParamArg.ShadowParam.IsKnockOut() ||
        textFieldParamArg.ShadowParam.IsHiddenObject())
        {
            assEndVar = PassShadow;
        }
    }

    geomArg->BlurX = 0;
    geomArg->BlurY = 0;
    UInt layerVar;

    GFxTextLineBuffer::Iterator linesItVar;
    for (assVar = assStartVar; assVar <= assEndVar; ++assVar)
    {

        layerVar = assStartVar;
#ifndef GFC_NO_GLYPH_CACHE
        const GFxGlyphParam& textParamVar = (assVar == PassText)?
        textFieldParamArg.TextParam:
        textFieldParamArg.ShadowParam;

        if (Cache.GetMaxNumTextures() > 1)
        layerVar = assVar;
#endif

        for(linesItVar = linesIterArg; linesItVar.IsVisible(); ++linesItVar)
        {
            GFxTextLineBuffer::Line& lineVar = *linesItVar;
            GFxTextLineBuffer::GlyphIterator glyphItVar = lineVar.Begin();
            for (; !glyphItVar.IsFinished(); ++glyphItVar)
            {
                GFxTextLineBuffer::GlyphEntry& glyphVar = glyphItVar.GetGlyph();

                if (assVar == PassShadow)
                glyphVar.ClearShadowInBatch();

                if (glyphVar.GetIndex() == ~0u)
                {
                    pdArg->VectorRenderingRequired = true;
                    continue;
                }

                if (glyphVar.IsCharInvisible())
                continue;

                if (!glyphVar.IsInBatch() && assVar == PassText)
                {
                    pdArg->VectorRenderingRequired = true;
                    continue;
                }

                GFxFontResource* resolvedFontVar = glyphItVar.GetFont();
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
                const GFxShapeCharacterDef* shapeVar = 0;
                bool canUseRasterVar = false;

#ifndef GFC_NO_GLYPH_CACHE
                Float screenFontSizeVar = geomArg->HeightRatio * glyphVar.GetFontSize();
                if (screenFontSizeVar < 1)
                screenFontSizeVar = 1;
                UInt snappedFontSizeVar = UInt(screenFontSizeVar + 0.5f);

                if (glyphParamVar.pFont->GetTextureGlyphData() == 0)
                {
                    canUseRasterVar =
                    textParamVar.IsOptRead() &&
                    textParamVar.GetBlurX() == 0 &&
                    textParamVar.GetBlurY() == 0 &&
                    assVar == PassText &&
                    glyphParamVar.pFont->IsHintedRasterGlyph(glyphParamVar.GlyphIndex, glyphParamVar.FontSize);

                    shapeVar = GetGlyphShape_NoLock(glyphParamVar.pFont,
                    glyphParamVar.GlyphIndex,
                    (textParamVar.IsOptRead() && assVar == PassText)?
                    snappedFontSizeVar : 0,
                    glyphItVar.IsFauxBold(),
                    glyphItVar.IsFauxItalic(),
                    contextArg.pLog);
                }

                if (shapeVar)
                {
                    GRectF boundsVar;
                    if (shapeVar->HasValidBounds())
                    boundsVar = shapeVar->GetBound();
                    else
                    resolvedFontVar->GetGlyphBounds(glyphVar.GetIndex(), &boundsVar);

                    if (!textParamVar.IsOptRead())
                    snappedFontSizeVar = snapFontSizeToRamp(snappedFontSizeVar);

                    Float outlineVar = textParamVar.GetOutline() * screenFontSizeVar * GFx_OutlineRatio;
                    Float blurXVar = textParamVar.GetBlurX() + outlineVar;
                    Float blurYVar = textParamVar.GetBlurY() + outlineVar;
                    if (blurXVar > geomArg->BlurX) geomArg->BlurX = blurXVar;
                    if (blurYVar > geomArg->BlurY) geomArg->BlurY = blurYVar;

                    Cache.CalcGlyphParam(screenFontSizeVar,
                    snappedFontSizeVar,
                    geomArg->HeightRatio,
                    boundsVar.Bottom - boundsVar.Top,
                    textParamVar,
                    &glyphParamVar,
                    &gvVar.FontSize,
                    &gvVar.GlyphScale);

                    if (textParamVar.IsOptRead() &&
                    shapeVar->GetHintedGlyphSize() == 0 &&
                    !canUseRasterVar &&
                    textParamVar.BlurX == 0)
                    {
                        Float glyphWidthVar = (boundsVar.Right - boundsVar.Left) * glyphParamVar.FontSize / 1024.0f;
                        if (3*glyphWidthVar < Cache.GetMaxGlyphHeight())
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

                glyphParamVar.SetFauxBold (glyphItVar.IsFauxBold());
                glyphParamVar.SetFauxItalic(glyphItVar.IsFauxItalic());
                if (!resolveTextureGlyph(&gvVar, glyphParamVar, canUseRasterVar, shapeVar, contextArg, true))
                pdArg->FailedGlyphs = true;

                if (gvVar.pTexture)
                {
                    if (assVar == PassShadow)
                    glyphVar.SetShadowInBatch();

                    pdArg->BatchVerifier.push_back(gvVar);

                    GFxBatchPackageData::BatchInfoKey bikVar(gvVar.pTexture, layerVar);
                    GFxBatchPackageData::BatchInfo* biVar = pdArg->BatchDesc.get(bikVar);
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
                    if (assVar == PassText)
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
    for (assVar = assStartVar; assVar <= assEndVar; ++assVar)
    {
        layerVar = assStartVar;

        GRectF visibleRectVar = geomArg->VisibleRect;
        if (assVar == PassShadow && textFieldParamArg.ShadowColor.GetAlpha() != 0)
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
        const GFxGlyphParam& textParamVar = (assVar == PassText)?
        textFieldParamArg.TextParam:
        textFieldParamArg.ShadowParam;

        if (Cache.GetMaxNumTextures() > 1)
        layerVar = assVar;
#endif

        for(linesItVar = linesIterArg; linesItVar.IsVisible(); ++linesItVar)
        {
            GFxTextLineBuffer::Line& lineVar = *linesItVar;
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
                GFxTextLineBuffer::GlyphEntry& glyphVar = glyphItVar.GetGlyph();
                advanceVar = glyphVar.GetAdvance();

                if (glyphVar.GetIndex() == ~0u)
                {
                    pdArg->VectorRenderingRequired = true;
                    continue;
                }

                if (glyphVar.IsCharInvisible())
                continue;

                if (assVar == PassShadow)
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

                GFxBatchPackageData::GlyphVerifier& gvVar = pdArg->BatchVerifier[gvIdxVar++];

                GFxBatchPackageData::BatchInfoKey bikVar(gvVar.pTexture, layerVar);
                GFxBatchPackageData::BatchInfo* biVar = pdArg->BatchDesc.get(bikVar);
                GASSERT(biVar != NULL);

                GFxBatchPackageData::BitmapDesc& bdVar = pdArg->Batch[biVar->Index + biVar->Count];
                Float scaleVar;

#ifndef GFC_NO_GLYPH_CACHE
                bool snapXVar = false;
                if (gvVar.pGlyph)
                {
                    if (!LockAllInFrame)
                    Cache.UnlockGlyph(gvVar.pGlyph);

                    const GFxGlyphRect& rVar = gvVar.pGlyph->Rect;
                    const GPoint<SInt16>& oVar = gvVar.pGlyph->Origin;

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

                    if (assVar == PassShadow)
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
                    const GFxTextureGlyph& tgVar = gdVar->GetTextureGlyph(glyphVar.GetIndex());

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
                bdVar.Color = (assVar == PassText) ? glyphItVar.GetColor() : textFieldParamArg.ShadowColor;

                if (assVar == PassText)
                {
                    GFx_ClipBitmapDesc(&bdVar, visibleRectVar);
                }
                else
                {
                    GFxBatchPackageData::BitmapDesc tmpVar = bdVar;
                    GFx_ClipBitmapDesc(&tmpVar, geomArg->VisibleRect);
                    if (tmpVar.Coords.Width()*2 > bdVar.Coords.Width())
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
#endif

// FUNCTION: 0x00972590 GFxTextLineBuffer::GlyphEntry::GetAdvance

// FUNCTION: 0x00972E30 GFxGlyphRasterCache::VerifyGlyphAndSendBack

// From src/ThirdParty_Scaleform/0x00972E80_FUN_00972E80.cpp
// FUNCTION: 0x00972E80
void Owner::FUN_00972E80(int p)
{
    block14 = *(Block28 *)p;
    obj4C->FUN_00972640(p);
    obj4C->unk9D8 = unk3C;
    obj4C->Init(unk40);
    obj4C->unk9E0 = unk44;
    int v = unk48;
    FUN_009728A0 *o = obj4C;
    o->unk1C = v;
    o->unk18 = v;
}

// FUNCTION: 0x00972EE0
bool GFxFontCacheManagerImpl::isOuterContourCW(const GCompoundShape &shapeArg) const
{
    UInt iVar, jVar;

    Float minX1Var = 1e10f;
    Float minY1Var = 1e10f;
    Float maxX1Var = -1e10f;
    Float maxY1Var = -1e10f;
    Float minX2Var = 1e10f;
    Float minY2Var = 1e10f;
    Float maxX2Var = -1e10f;
    Float maxY2Var = -1e10f;
    bool cwVar = true;

    for (iVar = 0; iVar < shapeArg.GetNumPaths(); ++iVar)
    {
        const GCompoundShape::SPath &athVar = shapeArg.GetPath(iVar);
        if (athVar.GetNumVertices() > 2)
        {
            GPointType v1Var = athVar.GetVertex(athVar.GetNumVertices() - 1);
            Float sumVar = 0;
            for (jVar = 0; jVar < athVar.GetNumVertices(); ++jVar)
            {
                const GPointType &v2Var = athVar.GetVertex(jVar);
                if (v2Var.x < minX1Var)
                    minX1Var = v2Var.x;
                if (v2Var.y < minY1Var)
                    minY1Var = v2Var.y;
                if (v2Var.x > maxX1Var)
                    maxX1Var = v2Var.x;
                if (v2Var.y > maxY1Var)
                    maxY1Var = v2Var.y;
                sumVar += v1Var.x * v2Var.y - v1Var.y * v2Var.x;
                v1Var = v2Var;
            }

            if (minX1Var < minX2Var || minY1Var < minY2Var || maxX1Var > maxX2Var || maxY1Var > maxY2Var)
            {
                minX2Var = minX1Var;
                minY2Var = minY1Var;
                maxX2Var = maxX1Var;
                maxY2Var = maxY1Var;
                cwVar = sumVar > 0;
            }
        }
    }
    return cwVar;
}

// FUNCTION: 0x00973FC0
GFxFontCacheManagerImpl::GFxFontCacheManagerImpl()
    : pRenderer(0), LockAllInFrame(false), RasterCacheWarning(true), VectorCacheWarning(true), unk18(1), unk1C(1),
      MaxVectorCacheSize(512), FauxItalicAngle(0.3f), FauxBoldRatio(0.055f)
{
    ItalicMtx = GMatrix2D::Shearing(0, -FauxItalicAngle);

    FontDisposer.Bind(this);
    FrameHandler.Bind(this);
#ifndef GFC_NO_GLYPH_CACHE
    UInt iVar;
    UInt rampVar = 0;
    for (iVar = 0; iVar < 256; ++iVar)
    {
        if (iVar > FontSizeRamp[rampVar + 1])
            ++rampVar;
        FontSizeMap[iVar] = (UByte)rampVar;
    }
#endif
}

// FUNCTION: 0x00974B30
void GFxFontCacheManagerImpl::CleanUpFont(GFxFontResource *fontArg)
{
    GLock::Locker lockVar(&StateLock);
    GFxFontResource **knownFontVar = KnownFonts.get(fontArg);
    if (knownFontVar)
    {
#ifndef GFC_NO_GLYPH_CACHE
        Cache.CleanUpFont(fontArg);
#endif
        fontArg->RemoveDisposeHandler(&FontDisposer);
        KnownFonts.remove(fontArg);
        GFxBatchPackage *bpVar = BatchPackageQueue.GetFirst();
        while (!BatchPackageQueue.IsNull(bpVar))
        {
            bool removeFlagVar = false;
            if (bpVar->Package)
            {
                for (UInt iVar = 0; iVar < bpVar->Package->BatchVerifier.size(); ++iVar)
                {
                    if (bpVar->Package->BatchVerifier[iVar].GlyphParam.pFont == fontArg)
                    {
                        removeFlagVar = true;
                        break;
                    }
                }
            }
            if (removeFlagVar)
            {

                delete bpVar->Package;
                bpVar->Package = 0;
            }
            bpVar = bpVar->pNext;
        }
    }
    VectorGlyphShape *shVar = VectorGlyphShapeList.GetFirst();
    while (!VectorGlyphShapeList.IsNull(shVar))
    {
        VectorGlyphShape *nextVar = shVar->pNext;
        if (shVar->pFont == fontArg)
        {

            shVar->pShape->Release();
            VectorGlyphCache.remove(
                VectorGlyphKey(shVar->pFont, shVar->GlyphIndex, shVar->HintedGlyphSize, shVar->Flags));
            VectorGlyphShapeList.Remove(shVar);
            VectorGlyphShapeStorage.Free(shVar);
        }
        shVar = nextVar;
    }
}

const GRectF &GFxFontCacheManagerImpl::AdjustBounds(GRectF *boundsArg, bool fauxBoldArg, bool fauxItalicArg) const
{
    if (fauxBoldArg)
    {
        Float fauxBoldWidthVar = FauxBoldRatio * 1024.0f;
        boundsArg->Left -= fauxBoldWidthVar;
        boundsArg->Right += fauxBoldWidthVar;
    }
    if (fauxItalicArg)
    {
        GPointF p1Var, p2Var;
        p1Var.x = boundsArg->Left;
        p1Var.y = boundsArg->Top;
        p2Var.x = boundsArg->Right;
        p2Var.y = boundsArg->Bottom;
        p1Var = ItalicMtx.Transform(p1Var);
        p2Var = ItalicMtx.Transform(p2Var);
        boundsArg->Left = p1Var.x;
        boundsArg->Right = p2Var.x;
    }
    return *boundsArg;
}

// The function below uses the older SDK shape layout (GFxShapeCharacterDef /
// GFxConstShapeNoStyles); the exe uses GFxShapeBase and its derived classes.
// Kept for reference, not compiled.
#if 0
void GFxFontCacheManagerImpl::copyAndTransformShape(GFxShapeNoStyles* dstArg,
const GFxShapeCharacterDef* srcArg,
GRectF* bboxArg,
bool fauxBoldArg, bool fauxItalicArg)
{
    if (!srcArg)
    return;
    GFxPathPacker athVar;
    Float fauxBoldWidthVar = FauxBoldRatio * 1024.0f;
    GPtr<GFxShapeNoStyles> fauxBoldShapeVar;
    if (fauxBoldArg)
    {
        fauxBoldShapeVar = *new GFxShapeNoStyles(ShapePageSize * 4);
        srcArg->MakeCompoundShape(&TmpShape1, 10);
        TmpShape1.ScaleAndTranslate(1, 1000, 0, 0);
        Stroker.SetWidth(isOuterContourCW(TmpShape1) ? fauxBoldWidthVar : -fauxBoldWidthVar);
        Stroker.SetLineJoin(GStrokerTypes::MiterJoin);
        TmpShape2.RemoveAll();
        Stroker.GenerateContour(TmpShape1, -1, TmpShape2);
        UInt iVar, jVar;
        for(iVar = 0; iVar < TmpShape2.GetNumPaths(); ++iVar)
        {
            const GCompoundShape::SPath& ath2Var = TmpShape2.GetPath(iVar);
            if (ath2Var.GetNumVertices() > 2)
            {
                const GPointType& pVar = ath2Var.GetVertex(0);
                athVar.Reset();
                athVar.SetFill0(1);
                athVar.SetFill1(0);
                athVar.SetMoveTo(SInt(pVar.x), SInt(pVar.y * 0.001f));
                for(jVar = 1; jVar < ath2Var.GetNumVertices(); ++jVar)
                {
                    const GPointType& pVar = ath2Var.GetVertex(jVar);
                    athVar.LineToAbs(SInt(pVar.x), SInt(pVar.y * 0.001f));
                }
                fauxBoldShapeVar->AddPath(&athVar);
            }
        }
        srcArg = fauxBoldShapeVar;
    }

    GPtr<GFxShapeCharacterDef::PathsIterator> pathsItVar = *srcArg->GetPathsIterator();
    GFxShapeCharacterDef::PathsIterator::StateInfo infoVar;

    GPointF p1Var, p2Var;

    while(pathsItVar->GetNext(&infoVar))
    {
        switch (infoVar.State)
        {
            case GFxShapeCharacterDef::PathsIterator::StateInfo::St_Setup:
            {
                Float axVar = infoVar.Setup.MoveX, ayVar = infoVar.Setup.MoveY;

                athVar.Reset();
                athVar.SetFill0(1);
                athVar.SetFill1(0);

                p1Var.x = axVar;
                p1Var.y = ayVar;
                if (fauxItalicArg)
                p1Var = ItalicMtx.Transform(p1Var);
                athVar.SetMoveTo(SInt(p1Var.x), SInt(p1Var.y));
            }
            break;
            case GFxShapeCharacterDef::PathsIterator::StateInfo::St_Edge:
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
                athVar.CurveToAbs(SInt(p1Var.x), SInt(p1Var.y), SInt(p2Var.x), SInt(p2Var.y));
            }
            else
            {
                p1Var.x = infoVar.Edge.Ax;
                p1Var.y = infoVar.Edge.Ay;
                if (fauxItalicArg)
                p1Var = ItalicMtx.Transform(p1Var);
                athVar.LineToAbs(SInt(p1Var.x), SInt(p1Var.y));
            }
            break;
            case GFxShapeCharacterDef::PathsIterator::StateInfo::St_NewPath:
            case GFxShapeCharacterDef::PathsIterator::StateInfo::St_NewShape:
            dstArg->AddPath(&athVar);
            break;
            default:;
        }
    }

    if (fauxBoldArg || fauxItalicArg)
    {
        dstArg->ComputeBound(bboxArg);
    }
}
#endif

GFxShapeCharacterDef *GFxFontCacheManagerImpl::GetGlyphShape(GFxFontResource *fontArg, UInt indexArg, UInt sizeArg,
                                                             bool fauxBoldArg, bool fauxItalicArg, GFxLog *logArg)
{

    GLock::Locker guardVar(&StateLock);
    return GetGlyphShape_NoLock(fontArg, indexArg, sizeArg, fauxBoldArg, fauxItalicArg, logArg);
}

// The function below uses the older SDK shape layout (GFxShapeCharacterDef /
// GFxConstShapeNoStyles); the exe uses GFxShapeBase and its derived classes.
// Kept for reference, not compiled.
#if 0
GFxShapeCharacterDef*
GFxFontCacheManagerImpl::GetGlyphShape_NoLock(GFxFontResource* fontArg, UInt indexArg, UInt sizeArg,
bool fauxBoldArg, bool fauxItalicArg,
GFxLog* logArg)
{

    if (!KnownFonts.get(fontArg))
    {
        KnownFonts.add(fontArg);
        fontArg->AddDisposeHandler(&FontDisposer);
    }

    if (!fontArg->HasNativeHinting() ||
    !fontArg->IsHintedVectorGlyph(indexArg, sizeArg))
    {
        sizeArg = 0;
    }

    UInt flagsVar = (fauxBoldArg ? GFxFont::FF_Bold : 0) |
    (fauxItalicArg ? GFxFont::FF_Italic : 0);

    VectorGlyphShape** shapePtrVar = VectorGlyphCache.get(VectorGlyphKey(fontArg, indexArg, sizeArg, flagsVar));
    if (shapePtrVar)
    {
        VectorGlyphShapeList.SendToBack(*shapePtrVar);
        if (LockAllInFrame)
        (*shapePtrVar)->Flags |= VectorGlyphShape::LockGlyphFlag;
        return (*shapePtrVar)->pShape;
    }

    GFxShapeCharacterDef* srcShapePtrVar = fontArg->GetGlyphShape(indexArg, sizeArg);
    if (srcShapePtrVar == 0)
    return 0;

    VectorGlyphShape* shapeVar;
    if (VectorGlyphCache.size() >= MaxVectorCacheSize)
    {
        shapeVar = VectorGlyphShapeList.GetFirst();
        if (shapeVar->Flags & VectorGlyphShape::LockGlyphFlag)
        {
            if (logArg && VectorCacheWarning)
            logArg->LogWarning("Warning: Increase vector glyph cache capacity - SetMaxVectorCacheSize().\n");
            VectorCacheWarning = false;
            return 0;
        }

        shapeVar->pShape->Release();
        VectorGlyphCache.remove(VectorGlyphKey(shapeVar->pFont,
        shapeVar->GlyphIndex,
        shapeVar->HintedGlyphSize,
        shapeVar->Flags));
        VectorGlyphShapeList.Remove(shapeVar);
        VectorGlyphShapeStorage.Free(shapeVar);
    }

    shapeVar = VectorGlyphShapeStorage.Allocate();
    shapeVar->pFont = fontArg;
    shapeVar->GlyphIndex = (UInt16)indexArg;
    shapeVar->HintedGlyphSize = (UInt8)sizeArg;
    shapeVar->Flags = (UInt8)flagsVar;
    shapeVar->pShape = new GFxShapeNoStyles(ShapePageSize);

    GRectF bboxVar;

    if (srcShapePtrVar->GetHintedGlyphSize())
    srcShapePtrVar->ComputeBound(&bboxVar);
    else
    fontArg->GetGlyphBounds(indexArg, &bboxVar);

    copyAndTransformShape(shapeVar->pShape, srcShapePtrVar, &bboxVar, fauxBoldArg, fauxItalicArg);
    shapeVar->pShape->SetBound(bboxVar);
    shapeVar->pShape->SetValidBoundsFlag(true);
    shapeVar->pShape->SetNonZeroFill(true);
    shapeVar->pShape->SetHintedGlyphSize(srcShapePtrVar->GetHintedGlyphSize());

    VectorGlyphShapeList.PushBack(shapeVar);
    VectorGlyphCache.add(VectorGlyphKey(fontArg, indexArg, sizeArg, flagsVar), shapeVar);

    if (LockAllInFrame)
    shapeVar->Flags |= VectorGlyphShape::LockGlyphFlag;

    return shapeVar->pShape;
}
#endif

void GFxFontCacheManagerImpl::UnlockAllGlyphs()
{
    GLock::Locker guardVar(&StateLock);
    if (LockAllInFrame)
    {
        VectorGlyphShape *shapeVar = VectorGlyphShapeList.GetFirst();
        while (!VectorGlyphShapeList.IsNull(shapeVar))
        {
            shapeVar->Flags &= ~VectorGlyphShape::LockGlyphFlag;
            shapeVar = GPodDList<VectorGlyphShape>::GetNext(shapeVar);
        }
#ifndef GFC_NO_GLYPH_CACHE
        Cache.UnlockAllGlyphs();
#endif
    }
    RasterCacheWarning = true;
    VectorCacheWarning = true;
}

void GFxFontCacheManagerImpl::RenEventHandler::OnEvent(GRenderer *rendererArg,
                                                       GRenderer::EventHandler::EventType eventTypeArg)
{
    pSelf->UnlockAllGlyphs();
    if (eventTypeArg == GRenderer::EventHandler::Event_RendererReleased)
    {
        if (pSelf->pRenderer && pSelf->pRenderer == rendererArg)
        {
            pSelf->pRenderer->RemoveEventHandler(&pSelf->FrameHandler);
            pSelf->pRenderer = NULL;
        }
    }
}

void GFxFontCacheManagerImpl::InitTextures(GRenderer *renArg)
{
    setRenderer(renArg);
#ifndef GFC_NO_GLYPH_CACHE
    Cache.InitTextures(renArg);
#endif
}

// Force out-of-line emission of inline
// GFxTextLineBuffer::GlyphEntry::GetAdvance (previously triggered by
// fillBatchPackage).
static SInt (GFxTextLineBuffer::GlyphEntry::*volatile s_forceEmitGetAdvance)() const =
    &GFxTextLineBuffer::GlyphEntry::GetAdvance;

// FUNCTION: 0x009759F0 GFxFontCacheManagerImpl::RemoveAll
