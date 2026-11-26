// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontResource.h"
#include "gfx/GFxStream.h"

// FUNCTION: 0x009637A0
void GFxFontData::ReadCodeTable(GFxStream* inArg)
{
    inArg->LogParse("reading code table at offset %d\n", inArg->Tell());

    GASSERT(CodeTable.is_empty());

    if (AreWideCodes())
    {
        for (UPInt iVar = 0, nVar = Glyphs.size(); iVar < nVar; iVar++)
            CodeTable.add(inArg->ReadU16(), (UInt16)iVar);
    }
    else
    {
        for (UPInt iVar = 0, nVar = Glyphs.size(); iVar < nVar; iVar++)
            CodeTable.add(inArg->ReadU8(), (UInt16)iVar);
    }
}
