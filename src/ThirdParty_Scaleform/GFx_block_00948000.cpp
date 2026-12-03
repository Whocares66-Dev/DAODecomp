// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxConstShapeNoStyles.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxShape.h"

// From src/ThirdParty_Scaleform/0x0094A5E0_FUN_0094A5E0.cpp
// FUNCTION: 0x0094A5E0
void GFxConstShapeNoStyles::MakeCompoundShapeImpl(GCompoundShape *cs, Float tolerance) const
{
    cs->RemoveAll();
    cs->SetCurveTolerance(tolerance);
    cs->SetNonZeroFill((Flags2C & 8) != 0);
    GFxSwfPathData::PathsIterator it = GetNativePathsIterator();
    while (!it.IsFinished())
    {
        it.AddForTessellation(cs);
    }
}
