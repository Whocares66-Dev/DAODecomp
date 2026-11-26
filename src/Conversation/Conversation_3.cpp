#include "CClientExoApp.h"
#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
#include "AIMaster.h"

extern CClientExoApp* g_clientExoApp;

class Conversation {
public:
    int* namePtr;
    unsigned int nameLen;
    char pad0[0x20 - 8];
    int HasConvHeader();
};

// From src/Conversation/0x007EF150_Conversation_HasConvHeader.cpp
// FUNCTION: 0x007EF150
int Conversation::HasConvHeader()
{
    int* p = namePtr;
    if (p != 0 && nameLen > 0x1c && p[0] == 0x20464647 && p[1] == 0x302e3456
        && p[3] == 0x564e4f43 && p[4] == 0x312e3056)
        return 1;
    return 0;
}

// From src/Conversation/0x007F26F0_Conversation_SendAmbientContinue.cpp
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
