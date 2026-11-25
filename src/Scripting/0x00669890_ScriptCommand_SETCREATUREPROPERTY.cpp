#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCCreatureStats {
public:
    void SetBase(unsigned int id, float value, int flag);
    void SetCurrent(unsigned int id, float value, int flag);
    void SetModifier(unsigned int id, float value, int flag);
};

class CClientExoApp {
public:
    void* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00669890
int ScriptCommand::SETCREATUREPROPERTY(int, int)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    float f;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    int flag = 1;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    char* creature = (char*)g_clientExoApp->GetCreatureById(objId);
    if (creature == 0)
        return 0;
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(creature + 0x7c4);
    if (attr->Get() == 0)
        return 0;
    switch (flag)
    {
    case 1:
    case 2:
        ((CCCreatureStats*)attr->Get())->SetBase(value, f, 1);
        return 0;
    case 3:
        ((CCCreatureStats*)attr->Get())->SetCurrent(value, f, 1);
        return 0;
    case 4:
        ((CCCreatureStats*)attr->Get())->SetModifier(value, f, 1);
        return 0;
    }
    return 0;
}
