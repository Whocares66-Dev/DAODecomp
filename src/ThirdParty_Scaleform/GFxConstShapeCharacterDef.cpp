// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxConstShapeCharacterDef.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxTagLoaders.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxRenderConfig.h"
#include "GFxPreprocessParams.h"

// FUNCTION: 0x009117E0
void GSTDCALL GFx_DefineShapeLoader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    UInt16 characterId = p->ReadU16();
    p->LogParse("  ShapeLoader: id = %d\n", characterId);

    GFxConstShapeCharacterDef *ch = new GFxConstShapeCharacterDef;
    int pos = p->Tell();
    int end = tagInfo.TagDataOffset + tagInfo.TagLength;
    GFxTagType tagType = tagInfo.TagType;
    ch->shape.Read(p, tagType, end - pos, true);

    GFxPreprocessParams *ppreprocess = p->GetLoadStates()->GetPreprocessParams();
    if (ppreprocess)
    {
        GFxRenderConfig config(ppreprocess->GetTessellateEdgeAA() ? GFxRenderConfig::RF_EdgeAA : 0, ~0U, ~0U);
        ch->vf10_0094C510(ppreprocess->GetTessellateScale(), config);
    }

    p->LogParse("  bound rect:");
    p->GetStream()->LogParseClass(ch->shape.Bound);

    p->AddResource(GFxResourceId(characterId), ch);
    if (ch)
        ch->Release();
}

// Shared with GFxShapeCharacterDef's slot 2 (0x009106F0).
UInt GFxConstShapeCharacterDef::GetResourceTypeCode() const
{
    return MakeTypeCode(RT_ShapeDef);
}

// Shared with GFxShapeCharacterDef's slot 9 (0x00910930).
void GFxConstShapeCharacterDef::vf09_00910930(const GRectF *bounds)
{
    shape.vf02_00455850(bounds);
}

// FUNCTION: 0x00948D20
bool GFxConstShapeCharacterDef::vf14_00948D20(const GFxConstShapeCharacterDef *other) const
{
    return shape.FUN_00947B00(const_cast<GFxConstShapeCharacterDef *>(other)->vf15_00818630());
}

// FUNCTION: 0x0094C4F0
void GFxConstShapeCharacterDef::vf12_0094C4F0(GCompoundShape *cs, Float tolerance)
{
    shape.FUN_0094A5E0(cs, tolerance);
}

// FUNCTION: 0x0094C510
void GFxConstShapeCharacterDef::vf10_0094C510(Float masterScale, const GFxRenderConfig &config)
{
    shape.FUN_0094AA90(masterScale, config, 100.0f);
}

// 0x0094D0C0 is folded with GFxShapeCharacterDef::Display (annotated there).
void GFxConstShapeCharacterDef::Display(GFxDisplayContext &context, GFxCharacter *inst)
{
    shape.FUN_0094C8F0(context, inst);
}

// FUNCTION: 0x00918370
GRectF GFxConstShapeCharacterDef::GetBoundsLocal() const
{
    return shape.Bound;
}

// Shared with GFxShapeCharacterDef's slot 6 (0x00918320).
GRectF GFxConstShapeCharacterDef::GetRectBoundsLocal() const
{
    GRectF bounds;
    shape.vf01_00948970(&bounds);
    return bounds;
}

// Shared with every constant-zero virtual (0x004137B0).
UInt GFxConstShapeCharacterDef::GetVersion() const
{
    return 0;
}

// Shared with GFxShapeCharacterDef::CreateCharacterInstance (0x0095B9C0).
GFxCharacter *GFxConstShapeCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id,
                                                                 GFxMovieDefImpl *)
{
    return new GFxGenericCharacter(this, parent, id);
}

// Shared with every getter of the shape member's address (0x00818630).
GFxConstShapeWithStyles *GFxConstShapeCharacterDef::vf15_00818630()
{
    return &shape;
}

const GFxConstShapeWithStyles *GFxConstShapeCharacterDef::vf16_00818630() const
{
    return &shape;
}

// FUNCTION: 0x00945EB0
void *GFxConstShapeCharacterDef::vf17_00945EB0() const
{
    return shape.GetPathsIterator();
}

// FUNCTION: 0x00910940
const UByte *GFxConstShapeCharacterDef::vf18_00910940() const
{
    return shape.vf16();
}

// Shared with GFxShapeCharacterDef's slot 19 (0x00910950).
UInt GFxConstShapeCharacterDef::vf19_00910950() const
{
    return shape.vf17();
}

// Shared with GFxShapeCharacterDef's slot 20 (0x00910960).
void GFxConstShapeCharacterDef::vf20_00910960(UInt *a, UInt *b) const
{
    shape.vf18(a, b);
}

// FUNCTION: 0x00948D10
UInt32 GFxConstShapeCharacterDef::vf13_00948D10() const
{
    return shape.ComputeGeometryHash();
}

// FUNCTION: 0x0094A470
void GFxConstShapeCharacterDef::vf11_0094A470(GRectF *out) const
{
    shape.GFxConstShapeNoStyles::ComputeBound(out);
}

// FUNCTION: 0x0094D0D0
bool GFxConstShapeCharacterDef::DefPointTestLocal(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
{
    return shape.GFxConstShapeNoStyles::PointTestLocal(pt, testShape, pinst);
}
