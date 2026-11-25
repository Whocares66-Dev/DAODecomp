#include "CClientOptions.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Copies the six live option groups to the saved options and optionally rebuilds video choices.

#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "SmartData/MemberIterator.h"  // verified class header (tools/adopt.py)


extern CClientOptions* g_ClientOptionsSaved;
// FUNCTION: 0x005E4880
void CClientOptions::CopyToSaved(bool rebuildVideoModes)
{
    int i = 0;
    do {
        {
        SmartData::SmartObject* e=*tabs.GetOrDefault(i);
        SmartData::MemberIterator it(static_cast<SmartData::IAttribute*>(e));
        if (it.IsValid()) {
            do {
                SmartData::SmartObject** s2=g_ClientOptionsSaved->tabs.GetOrDefault(i);
                void* name = it.GetName();
                SmartData::IAttribute* dst = reinterpret_cast<SmartData::IAttribute*>(reinterpret_cast<char*>(*s2)+0x1c);
                unsigned int r = dst->GetMemberId(name);
                SmartData::IAttribute* obj = (SmartData::IAttribute*)((Stub*)dst)->CallVirtualSlot0(r);
                obj->SetFromAttribute(it.GetValue());
                it.MoveNext();
            } while (it.IsValid());
        }
        }
        i = i + 1;
    } while (i < 6);
    if (rebuildVideoModes) {
        BuildResolutionChoices();
    }
}
