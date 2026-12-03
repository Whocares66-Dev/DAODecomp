// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxMesh.h"

// From src/ThirdParty_Scaleform/0x009471D0_FUN_009471D0.cpp
// FUNCTION: 0x009471D0
void GFxShapeBase::ResetCache()
{
    for (int i = CachedMeshes.GetLowerBound(); i <= CachedMeshes.GetUpperBound(); ++i)
    {
        GFxMeshSet *p = CachedMeshes[i];
        if (p)
            delete p;
        CachedMeshes[i] = 0;
    }
    PreTessellatedScaleKey = 0x7fffffff;
}
