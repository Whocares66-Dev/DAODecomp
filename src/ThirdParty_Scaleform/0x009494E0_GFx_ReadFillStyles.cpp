// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxShape.h"

// FUNCTION: 0x009494E0
static int GFx_ReadFillStyles(GTL::garray<GFxFillStyle>* stylesArg, GFxLoadProcess* pArg, GFxTagType tagTypeArg)
{
    UInt fillStyleCountVar = pArg->ReadU8();
    if (tagTypeArg > GFxTag_DefineShape)
    {
        if (fillStyleCountVar == 0xFF)
            fillStyleCountVar = pArg->ReadU16();
    }
    int offVar = pArg->Tell();

    if (stylesArg)
    {
        pArg->LogParse("  GFx_ReadFillStyles: count = %d\n", fillStyleCountVar);

        UInt baseIndexVar = (UInt)stylesArg->size();
        if (fillStyleCountVar)
            stylesArg->resize(baseIndexVar + fillStyleCountVar);
        for (UInt iVar = 0; iVar < fillStyleCountVar; iVar++)
        {
            pArg->AlignStream();
            (*stylesArg)[baseIndexVar + iVar].Read(pArg, tagTypeArg);
        }
    }
    else if (fillStyleCountVar > 0)
    {
        pArg->LogError("Error: GFx_ReadFillStyles, trying to read %d fillstyles into no-style shape\n", fillStyleCountVar);
    }
    return offVar;
}

int CallReadFillStyles1(GTL::garray<GFxFillStyle>* s, GFxLoadProcess* p, GFxTagType t)
{
    return GFx_ReadFillStyles(s, p, t);
}

int CallReadFillStyles2(GTL::garray<GFxFillStyle>* s, GFxLoadProcess* p, GFxTagType t)
{
    return GFx_ReadFillStyles(s, p, t);
}
