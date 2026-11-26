#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxCharacter.h"

// From src/ThirdParty_Scaleform/0x009811A0_FUN_009811A0.cpp
// FUNCTION: 0x009811A0
GASEnvironment* GASAsFunctionObject::GetEnvironment(const GASFnCall& fn, GPtr<GFxASCharacter>* ptargetCh) throw()
{
    GPtr<GFxASCharacter> ptarget = GetTargetCharacter();
    GASEnvironment* penv = 0;
    if (ptarget)
        penv = ptarget->GetASEnvironment();
    if (ptargetCh)
        *ptargetCh = ptarget;
    if (!penv)
        penv = fn.Env;
    return penv;
}

// From src/ThirdParty_Scaleform/0x00981AA0_FUN_00981AA0.cpp
// FUNCTION: 0x00981AA0
GASObject* GASAsFunctionObject::CreateNewObject(GASStringContext* psc) const throw()
{
    return new GASObject(psc);
}
