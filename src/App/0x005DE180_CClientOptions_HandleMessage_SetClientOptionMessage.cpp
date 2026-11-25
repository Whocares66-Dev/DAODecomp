// Candidate for 0x005DE180 CClientOptions::HandleMessage_SetClientOptionMessage.
#include "CClientOptions.h"
#include "SetClientOptionMessage.h"
#include "Stub.h"

// FUNCTION: 0x005DE180
bool CClientOptions::HandleMessage_SetClientOptionMessage(const ::SetClientOptionMessage& message)
{
    ::SetClientOptionMessage* msg = const_cast< ::SetClientOptionMessage*>(&message);
    ECBase::ECString* name = &msg->name;
    int dot = name->find(L'.', 0);
    if (dot >= 0) {
        ECBase::ECString prefix = name->CheckedSubstring(0, dot);
        ECBase::ECString rest = name->CheckedSubstring(dot + 1, 0xffffffff);
        unsigned int id = GetMemberId(&prefix);
        SmartData::IAttribute* sub = (SmartData::IAttribute*)((Stub*)&static_cast<SmartData::IAttribute&>(*this))->CallVirtualSlot0(id);
        unsigned int id2 = sub->GetMemberId(&rest);
        SmartData::IAttribute* sub2 = (SmartData::IAttribute*)((Stub*)sub)->CallVirtualSlot0(id2);
        sub2->SetFromText(&msg->value);
    } else {
        unsigned int id = GetMemberId(name);
        SmartData::IAttribute* sub = (SmartData::IAttribute*)((Stub*)&static_cast<SmartData::IAttribute&>(*this))->CallVirtualSlot0(id);
        sub->SetFromText(&msg->value);
    }
    ApplyAudioOptions();
    return true;
}
