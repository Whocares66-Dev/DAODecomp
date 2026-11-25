#include "SmartData/Attribute.h"
#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class ItemLocation {
public:
    unsigned int GetItemAt(int* index);
    static int s_invalidLocation;
};

class GameObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual unsigned int vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual unsigned int vslot24();
    char pad0[0x10];
    unsigned char type;   // +0x14
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D95E0
int ClientScriptCommand::GETMONEY(int commandId, int argumentCount)
{
    void* obj;
    int value = 0;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    GameObject* go = (GameObject*)g_clientExoApp->GetGameObjectById((int)obj);
    if (go == 0)
        goto push;
    if (go->type == 6) {
        unsigned int p = go->vslot10();
        if (p == 0)
            goto push;
        value = ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(p + 0xbf0))->Get() + 0x28))->Get() + 0x90))->Get();
    } else {
        if (go->type != 0x0a)
            goto push;
        unsigned int p = go->vslot24();
        if (p == 0)
            goto push;
        unsigned int item = ((ItemLocation*)((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(p + 0x678))->Get())->GetItemAt(&ItemLocation::s_invalidLocation);
        if (item == 0 || *(short*)(item + 0x464) != 0x11)
            goto push;
        value = ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(item + 0x5f0))->Get();
    }
push:
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}
