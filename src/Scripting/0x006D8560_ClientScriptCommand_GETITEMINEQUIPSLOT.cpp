#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)
class CVirtualMachine { public: int StackPopInteger(int*); int StackPopObject(unsigned*); int StackPushObject(int); };
extern CVirtualMachine* g_VirtualMachine;
extern bool DAT_00B59409;
typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ObjectAttribute;
class EquipSlotKey { public: int pad[6]; EquipSlotKey(int*); };
class Stub { public: unsigned char GetByte_0xC(); };
class Item { public: int pad0; ObjectAttribute attr; char pad1[0x5d0-4-sizeof(ObjectAttribute)]; Stub stub; };
class ItemLocation { public: Item* GetItemAt(EquipSlotKey*); };
class Equipment { public: int GetSetCount(); };
class ObjBody { public: char pad[0xbe0]; ObjectAttribute attr; };
class CGameObjectArray { public: bool GetGameObject(unsigned int, int*); };
class CClientExoApp { public: char pad[0xcc]; CGameObjectArray* objArray; };
extern CClientExoApp* g_clientExoApp;
class ClientScriptCommand { public: int GETITEMINEQUIPSLOT(int,int); };
// FUNCTION: 0x006D8560
int ClientScriptCommand::GETITEMINEQUIPSLOT(int, int)
{
    struct { int slot; int type; CGameObject* gameObj; unsigned objId; int pair[2]; } v;
    int defaultSlot = -1;
    v.slot = defaultSlot;
    v.gameObj = 0;
    int result = defaultSlot;
    if (!g_VirtualMachine->StackPopInteger(&v.type)) return -639;
    if (!g_VirtualMachine->StackPopObject(&v.objId)) return -639;
    if (!g_VirtualMachine->StackPopInteger(&v.slot)) return -639;
    if ((unsigned)v.type > 0x13) goto end;
    CGameObjectArray* objects = g_clientExoApp->objArray;
    bool ok = objects->GetGameObject(v.objId, (int*)&v.gameObj);
    if (ok != DAT_00B59409) goto end;
    {
        ObjBody* body = (ObjBody*)v.gameObj->vf10();
        if (!body) goto end;
        ObjectAttribute* attr = &body->attr;
        if (!attr->Get()) goto end;
        if (v.slot >= ((Equipment*)attr->Get())->GetSetCount() || v.slot < 0) goto end;
        Item* item = 0;
        if (v.type == 0) {
            v.pair[0] = 13; v.pair[1] = defaultSlot;
            EquipSlotKey key(v.pair);
            item = ((ItemLocation*)attr->Get())->GetItemAt(&key);
        }
        if (!item) {
            v.pair[0] = v.type; v.pair[1] = v.slot;
            EquipSlotKey key(v.pair);
            item = ((ItemLocation*)attr->Get())->GetItemAt(&key);
            if (!item) goto end;
        }
        if (item->stub.GetByte_0xC()) goto end;
        result = (int)item->attr.Get();
    }
end:
    return g_VirtualMachine->StackPushObject(result) ? 0 : -638;
}

