// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GFxShapeNoStyles.h"

static __forceinline UByte &HintedGlyphSizeByte(GFxShapeBase *shape)
{
    return (&shape->Flags2C)[1];
}

// Retrieves a vector glyph and moves it to the front of the cache, evicting an
// unlocked glyph if needed.
// From src/ThirdParty_Scaleform/0x00975610_FUN_00975610.cpp
// FUNCTION: 0x00975610
GFxShapeCharacterDef *GFxFontCacheManagerImpl::GetGlyphShape_NoLock(GFxFontResource *fontArg, UInt indexArg,
                                                                    UInt sizeArg, bool fauxBoldArg, bool fauxItalicArg,
                                                                    GFxLog *logArg)
{
    if (!KnownFonts.get(fontArg))
    {
        KnownFonts.add(fontArg);
        fontArg->AddDisposeHandler(&FontDisposer);
    }

    if (!fontArg->HasNativeHinting() || !fontArg->IsHintedVectorGlyph(indexArg, sizeArg))
    {
        sizeArg = 0;
    }

    UInt flagsVar = (fauxBoldArg ? GFxFont::FF_Bold : 0) | (fauxItalicArg ? GFxFont::FF_Italic : 0);

    VectorGlyphShape **shapePtrVar = VectorGlyphCache.get(VectorGlyphKey(fontArg, indexArg, sizeArg, flagsVar));
    if (shapePtrVar)
    {
        VectorGlyphShapeList.SendToBack(*shapePtrVar);
        if (LockAllInFrame)
            (*shapePtrVar)->Flags |= VectorGlyphShape::LockGlyphFlag;
        (*shapePtrVar)->pShape->AddRef();
        return reinterpret_cast<GFxShapeCharacterDef *>((*shapePtrVar)->pShape);
    }

    GPtr<GFxShapeBase> srcShapePtrVar = *fontArg->GetGlyphShape(indexArg, sizeArg);
    if (!srcShapePtrVar)
        return 0;

    VectorGlyphShape *shapeVar;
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
        VectorGlyphCache.remove(
            VectorGlyphKey(shapeVar->pFont, shapeVar->GlyphIndex, shapeVar->HintedGlyphSize, shapeVar->Flags));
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

    if (HintedGlyphSizeByte(srcShapePtrVar))
        srcShapePtrVar->ComputeBound(&bboxVar);
    else
        fontArg->GetGlyphBounds(indexArg, &bboxVar);

    copyAndTransformShape(shapeVar->pShape, srcShapePtrVar, &bboxVar, fauxBoldArg, fauxItalicArg);
    shapeVar->pShape->Bound = bboxVar;
    shapeVar->pShape->SetValidBoundsFlag(true);
    shapeVar->pShape->Flags2C |= 8;
    HintedGlyphSizeByte(shapeVar->pShape) = HintedGlyphSizeByte(srcShapePtrVar);

    VectorGlyphShapeList.PushBack(shapeVar);
    VectorGlyphCache.add(VectorGlyphKey(fontArg, indexArg, sizeArg, flagsVar), shapeVar);

    if (LockAllInFrame)
        shapeVar->Flags |= VectorGlyphShape::LockGlyphFlag;

    shapeVar->pShape->AddRef();
    return reinterpret_cast<GFxShapeCharacterDef *>(shapeVar->pShape);
}

// Handles a character property and delegates to its associated handler.
// From src/ThirdParty_Scaleform/0x0097EE60_FUN_0097EE60.cpp
// FUNCTION: 0x0097EE60
bool GFxASCharacter::DeleteMember(GASStringContext *psc, const GASString &name)
{
    if (IsStandardMember(name))
    {
        StandardMember member = GetStandardMemberConstant(name);
        if (member != M_InvalidMember && member <= M_SharedPropertyEnd && ((1 << member) & GetStandardMemberBitMask()))
        {
            if (member == M_useHandCursor)
            {
                UndefineUseHandCursorFlag();
                return true;
            }
            return false;
        }
    }
    GASObject *object = GetASObject();
    if (object)
    {
        GPtr<GASObject> keepAlive(object);
        if (static_cast<GASObjectInterface *>(object)->DeleteMember(psc, name))
            return true;
    }
    return false;
}
