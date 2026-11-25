#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "ECBase/ECDynArray.h"
#include <windows.h>






class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0066DD80
int ScriptCommand::ISMODALABILITYACTIVE(int, int)
{
    int flags = 0x80000000;
    int obj = -1;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flags) == 0)
        return -639;
    int creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
    {
        SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* a = (SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(creature + 0x7c4);
        char* p = (char*)a->Get();
        unsigned int f = flags;
        bool b = ((ECBase::ECDynArray<unsigned int>*)(p + 0xf8))->VectorContains(f);
        value = (b == true);
    }
    int pushed = g_pVirtualMachine->StackPushInteger(value);
    return (pushed != 0) ? 0 : -638;
}
