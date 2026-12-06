// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxObjectProto.h"

// From src/ThirdParty_Scaleform/0x00981020_FUN_00981020.cpp
// FUNCTION: 0x00981020
void GASSuperObject::ResetAltProto()
{
    if (SavedProto)
    {
        SuperProto = SavedProto;
        SavedProto = NULL;
        pProto = SuperProto;
    }
}
