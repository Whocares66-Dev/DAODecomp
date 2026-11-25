#include "SmartData/Attribute.h"
#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>





class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



typedef int (__thiscall *VFn)(void*);

// FUNCTION: 0x006D8900
int ClientScriptCommand::GETISDEAD(int commandId, int argumentCount)
{
    int value = 0;
    int obj = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    char* o = (char*)g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        if (((VFn)((void**)(*(void**)o))[4])(o) != 0) {
            char* p = (char*)((VFn)((void**)(*(void**)o))[4])(o);
            SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* a = (SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(p + 0x7c4);
            if (a->Get() != 0) {
                value = ((VFn)((void**)(*(void**)p))[0x1d0 / 4])(p);
            }
        }
    }
    int r = g_VirtualMachine->StackPushInteger(value);
    return (r != 0) ? 0 : -0x27e;
}
