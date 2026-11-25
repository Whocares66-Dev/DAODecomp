#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

struct ItemLocationKey {
    int unk0;
    int unk4;
    int unk8;
    int unk0C;
    int unk10;
    int unk14;
};

class ItemLocation {
public:
    ItemLocationKey FindItemLocationOrInvalid(void* item);
};





class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
    int GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00665410
int ScriptCommand::GETITEMEQUIPSLOT(int, int)
{
    int slot = 0xff;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0 && *(unsigned int*)((char*)item + 0x4a8) != 0xffffffff) {
        int creature = g_clientExoApp->GetCreatureById(*(unsigned int*)((char*)item + 0x4a8));
        if (creature != 0) {
            SmartData::Attribute<ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)creature + 0xbe0);
            slot = attr->Get()->FindItemLocationOrInvalid(item).unk8;
        }
    }
    return g_pVirtualMachine->StackPushInteger(slot) != 0 ? 0 : -638;
}
