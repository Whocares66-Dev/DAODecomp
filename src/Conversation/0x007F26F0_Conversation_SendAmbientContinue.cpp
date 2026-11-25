#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
// Candidate for 0x007F26F0 Conversation::SendAmbientContinue.







#include "AIMaster.h"


class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x007F26F0
void __cdecl SendAmbientContinue(void* creature)
{
    CScriptEvent* ev = 0;
    if (creature != 0)
    {
        CClientExoApp* app = g_clientExoApp;
        if (app != 0)
        {
            AIMaster* ai = app->aiMaster;
            if (ai != 0)
            {
                ev = new CScriptEvent();
                SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)creature + 4);
                ev->type = 0x402;
                ev->creator = attr->Get();
                ev->SetObject(0, attr->Get());
                ev->target = attr->Get();
                ai->DeliverNow(attr->Get(), attr->Get(), 10, ev);
                typedef void (__thiscall *VFn)(void*);
                int* vt = *(int**)creature;
                VFn fn = (VFn)vt[0x57];
                fn(creature);
            }
        }
    }
}
