// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShapeBase.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxStyles.h"

int __fastcall FUN_00944420(const char *value);

static __forceinline void SelectFill(const GFxShapeBase *self, const GCompoundShape *&cs, int &result)
{
    const GCompoundShape::SPath &path = cs->GetPath(0);
    int b = path.GetRightStyle();
    int a = path.GetLeftStyle();
    if ((a < 0) != (b < 0) && path.GetLineStyle() < 0)
    {
        if (a < 0)
            a = b;
        cs = 0;
        const GFxFillStyle *pfillStyles = self->vf10_00944580((UInt *)&cs);
        if (a < (int)cs && !(char)FUN_00944420((const char *)&pfillStyles[a]))
        {
            result = -1;
            return;
        }
        result = a;
    }
}

// Selects a nonnegative fill index when a shape has a single textured fill path.
// From src/ThirdParty_Scaleform/0x009461D0_FUN_009461D0.cpp
// FUNCTION: 0x009461D0
int GFxShapeBase::SelectSingleTexturedFill(const GCompoundShape *cs) const
{
    int result = -1;
    if ((Flags2C & Flags_StylesSupport) && cs->GetNumPaths() == 1)
        SelectFill(this, cs, result);
    return result;
}
