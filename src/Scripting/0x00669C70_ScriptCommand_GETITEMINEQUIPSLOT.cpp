#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopObject(unsigned* value);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern bool DAT_00B59409;
extern int DAT_00B5940C;

class EquipSlotKey {
public:
    int pad[6];
    EquipSlotKey(int* pair);
};

class Stub {
public:
    unsigned char GetByte_0xC();
};

class Item {
public:
    int pad0;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
    char pad1[0x5d0 - 4 - sizeof(SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>)];
    Stub stub;
};

class ItemLocation {
public:
    Item* GetItemAt(EquipSlotKey* key);
};

class ObjBody {
public:
    char pad[0xbe0];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, int* out);
};

class CClientExoApp {
public:
    char pad[0xcc];
    CGameObjectArray* objArray;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETITEMINEQUIPSLOT(int, int);
};

// FUNCTION: 0x00669C70
int ScriptCommand::GETITEMINEQUIPSLOT(int, int argc)
{
    struct { CGameObject* gameObj; int type; int slot; unsigned objId; int pair[2]; } v;
    v.gameObj = 0;
    if (g_pVirtualMachine->StackPopInteger(&v.type) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&v.objId) == 0)
        return -639;
    int defaultSlot = -1;
    v.slot = defaultSlot;
    if (argc >= 3) {
        if (g_pVirtualMachine->StackPopInteger(&v.slot) == 0)
            return -639;
    }
    CGameObjectArray* objects = g_clientExoApp->objArray;
    int result = DAT_00B5940C;
    bool ok = objects->GetGameObject(v.objId, (int*)&v.gameObj);
    if (ok != DAT_00B59409)
        goto end;
    {
        ObjBody* body = (ObjBody*)v.gameObj->vf10();
        if (body == 0)
            goto end;
        if (body->attr.Get() == 0)
            goto end;
        Item* item = 0;
        if (v.type == 0) {
            v.pair[0] = 0xd;
            v.pair[1] = defaultSlot;
            EquipSlotKey key1(v.pair);
            item = ((ItemLocation*)body->attr.Get())->GetItemAt(&key1);
        }
        if (item == 0) {
            v.pair[0] = v.type;
            v.pair[1] = v.slot;
            EquipSlotKey key2(v.pair);
            item = ((ItemLocation*)body->attr.Get())->GetItemAt(&key2);
            if (item == 0)
                goto end;
        }
        if (item->stub.GetByte_0xC() != 0)
            goto end;
        result = (int)item->attr.Get();
    }
end:
    return g_pVirtualMachine->StackPushObject(result) ? 0 : -638;
}



