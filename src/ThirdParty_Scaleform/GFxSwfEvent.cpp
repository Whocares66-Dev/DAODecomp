// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"

// From src/ThirdParty_Scaleform/0x009572D0_GFxSwfEvent_Read.cpp
// FUNCTION: 0x009572D0
void GFxSwfEvent::Read(GFxStream *in, UInt32 flags)
{
    Event = GFxEventId(flags);
    UInt32 eventLength = in->ReadU32();
    if (Event.Id & GFxEventId::Event_KeyPress)
    {
        UByte keyCode = in->ReadU8();
        Event.KeyCode = keyCode;
        --eventLength;
        in->LogParse("---- GFxSwfEvent::Read -- Event_KeyPress found, key code is %d\n", Event.KeyCode);
    }
    if (in->IsVerboseParseAction())
    {
        in->LogParseAction("---- actions for event 0x%X (%s)\n", Event.Id,
                           GASStringBuiltinManager::GetBuiltinCStr(Event.GetFunctionNameBuiltinType()));
    }
    pActionOpData = *new GASActionBufferData();
    pActionOpData->Read(in);
    if (pActionOpData->GetLength() != eventLength)
    {
        in->LogError("Error: GFxSwfEvent::Read - EventLength = %d, but read %d\n", eventLength,
                     pActionOpData->GetLength());
        if (eventLength > pActionOpData->GetLength())
        {
            UInt32 diff = eventLength - pActionOpData->GetLength();
            for (UInt32 i = 0; i < diff; ++i)
                in->ReadU8();
        }
        else
        {
            in->SetPosition(in->Tell() - pActionOpData->GetLength() + eventLength);
        }
    }
}

// From src/ThirdParty_Scaleform/0x009574A0_GFxSwfEvent_AttachTo.cpp
// FUNCTION: 0x009574A0
void GFxSwfEvent::AttachTo(GFxASCharacter *ch) const
{
    if (pActionOpData && !pActionOpData->IsNull())
    {
        GTL::garray<GASWithStackEntry> emptyWithStack;
        GASEnvironment *penv = ch->GetASEnvironment();
        GPtr<GASActionBuffer> pbuff = *new GASActionBuffer(penv->GetSC(), pActionOpData);
        GASValue val(GASFunctionRef(*new GASAsFunctionObject(penv, pbuff, 0, pActionOpData->GetLength(), emptyWithStack,
                                                             GASActionBuffer::Exec_Event)));
        ch->SetEventHandlers(Event, val);
    }
}
