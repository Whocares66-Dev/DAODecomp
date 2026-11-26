// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x009574A0
void GFxSwfEvent::AttachTo(GFxASCharacter* ch) const
{
    if (pActionOpData && !pActionOpData->IsNull())
    {
        GTL::garray<GASWithStackEntry> emptyWithStack;
        GASEnvironment* penv = ch->GetASEnvironment();
        GPtr<GASActionBuffer> pbuff = *new GASActionBuffer(penv->GetSC(), pActionOpData);
        GASValue val(GASFunctionRef(new GASAsFunctionObject(
            penv, pbuff, 0, pActionOpData->GetLength(), emptyWithStack, GASActionBuffer::Exec_Event)));
        ch->SetEventHandlers(Event, val);
    }
}
