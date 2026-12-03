// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxPlayerImpl.h"

// From src/ThirdParty_Scaleform/0x00981120_FUN_00981120.cpp
// FUNCTION: 0x00981120
GFxASCharacter *GASAsFunctionObject::GetTargetCharacter() throw()
{
    GPtr<GFxMovieRoot> proot = pRoot;
    if (proot)
        return TargetHandle->ResolveCharacter(proot);
    return 0;
}
