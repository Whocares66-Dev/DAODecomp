#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxPlayerImpl.h"

// FUNCTION: 0x00981970
GASAsFunctionObject::GASAsFunctionObject(GASEnvironment* penv, GASActionBuffer* ab, int start, int length,
    const GTL::garray<GASWithStackEntry>& withStack, int execType) throw()
    : GASFunctionObject(0), pActionBuffer(ab), WithStack(withStack), StartPc(start), Length(length),
      Args(GASAsFunctionObject::ArgSpec(0, penv->GetBuiltin(GASBuiltin_empty_))),
      Function2Flags(0), ExecType((UByte)execType), LocalRegisterCount(0)
{
    if (execType != GASActionBuffer::Exec_Event)
    {
        GFxASCharacter* ptarget = penv->GetTarget();
        TargetHandle = ptarget->GetCharacterHandle();
        pRoot = ptarget->GetMovieRoot();
    }
}
