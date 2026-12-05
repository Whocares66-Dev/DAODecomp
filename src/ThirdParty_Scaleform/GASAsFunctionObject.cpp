// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxPlayerImpl.h"

// From src/ThirdParty_Scaleform/0x009811A0_FUN_009811A0.cpp

// FUNCTION: 0x009811A0
GASEnvironment *GASAsFunctionObject::GetEnvironment(const GASFnCall &fn, GPtr<GFxASCharacter> *ptargetCh) throw()
{
    GPtr<GFxASCharacter> ptarget = GetTargetCharacter();
    GASEnvironment *penv = 0;
    if (ptarget)
        penv = ptarget->GetASEnvironment();
    if (ptargetCh)
        *ptargetCh = ptarget;
    if (!penv)
        penv = fn.Env;
    return penv;
}

// Members release themselves: the argument specs, the with-stack, the action
// buffer, the target handle and the root reference, in that order (implicitly
// generated destructor, emitted via GASAsFunctionObject's vftable).
// FUNCTION: 0x00981AE0 GASAsFunctionObject::~GASAsFunctionObject

// From src/ThirdParty_Scaleform/0x00981970_FUN_00981970.cpp
// FUNCTION: 0x00981970
GASAsFunctionObject::GASAsFunctionObject(GASEnvironment *penv, GASActionBuffer *ab, int start, int length,
                                         const GTL::garray<GASWithStackEntry> &withStack, int execType) throw()
    : GASFunctionObject(0), pActionBuffer(ab), WithStack(withStack), StartPc(start), Length(length),
      Args(GASAsFunctionObject::ArgSpec(0, penv->GetBuiltin(GASBuiltin_empty_))), Function2Flags(0),
      ExecType((UByte)execType), LocalRegisterCount(0)
{
    if (execType != GASActionBuffer::Exec_Event)
    {
        GFxASCharacter *ptarget = penv->GetTarget();
        TargetHandle = ptarget->GetCharacterHandle();
        pRoot = ptarget->GetMovieRoot();
    }
}

// From src/ThirdParty_Scaleform/0x00981AA0_FUN_00981AA0.cpp
// FUNCTION: 0x00981AA0
GASObject *GASAsFunctionObject::CreateNewObject(GASEnvironment *penv) const throw()
{
    return new GASObject(penv);
}
