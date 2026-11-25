#include "CClientOptions.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Copies the six live option groups to the saved options and optionally rebuilds video choices.

#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "SmartData/MemberIterator.h"  // verified class header (tools/adopt.py)
#include "Stub.h"

namespace Input {
void LoadKeyBindings();
}
// FUNCTION: 0x005E49C0
void CClientOptions::CopyTabFrom(CClientOptions* source, unsigned group)
{
    if (group <= 5) {
        {
            SmartData::SmartObject* e = *tabs.GetOrDefault(group);
            SmartData::MemberIterator it(static_cast<SmartData::IAttribute*>(e));
            if(it.IsValid()) {
                do {
                    SmartData::IAttribute* val = static_cast<SmartData::IAttribute*>(it.GetValue());
                    SmartData::SmartObject** slot = source->tabs.GetOrDefault(group);
                    void* name = it.GetName();
                    SmartData::IAttribute* sub = reinterpret_cast<SmartData::IAttribute*>(reinterpret_cast<char*>(*slot)+0x1c);
                    unsigned id = sub->GetMemberId(name);
                    SmartData::IAttribute* attr = (SmartData::IAttribute*)((Stub*)sub)->CallVirtualSlot0(id);
                    val->SetFromAttribute(attr);
                    it.MoveNext();
                } while(it.IsValid());
            }
        }
        if(group==3) ApplyAudioOptions();
        else if(group==4) BuildResolutionChoices();
        else if(group==2) Input::LoadKeyBindings();
    }
}
