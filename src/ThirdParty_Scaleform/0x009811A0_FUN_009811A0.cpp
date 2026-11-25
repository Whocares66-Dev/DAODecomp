#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxCharacter.h"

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
