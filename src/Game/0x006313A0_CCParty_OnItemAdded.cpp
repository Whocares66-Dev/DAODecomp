#include "CGameObject.h"
typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> UIntAttribute;

class Stub {
public:
    void* GetAddress_0xC();
};

class Notifications {
public:
    void AddItemsReceived();
};

class ItemLocation {
public:
    char pad0[0x28];
    UIntAttribute attr28;
    int GetItemCount();
};

class CCItem {
public:
    char pad0[0x620];
    UIntAttribute attr620;
    char pad1[0x660 - 0x630];
    UIntAttribute attr660;
};

class CClientExoApp {
public:
    int GetControlledCreatureId();
    void* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;

class ItemPossessor {
public:
    int pad0[(0x19c - 4) / 4];
    void* inventory;                 // 0x19c
    int pad1[(0x2c0 - 0x1a0) / 4];
    Notifications notifications;     // 0x2c0
    char pad2[0x439 - 0x2c1];
    unsigned char inventoryFullFlag; // 0x439
    virtual void OnItemAdded(void* item);
    void RaiseInventoryAddedEvent(void* item);
};

class CCParty {
public:
    void OnItemAdded(void* item);
    void AddItemAbilityToMembers(void* item);
};

// FUNCTION: 0x006313A0
void CCParty::OnItemAdded(void* item)
{
    ItemPossessor* ip = (ItemPossessor*)this;
    CCItem* it = (CCItem*)item;
    ip->ItemPossessor::OnItemAdded(item);

    ItemLocation* loc = *(ItemLocation**)((Stub*)((char*)ip->inventory + 8))->GetAddress_0xC();
    if (loc != 0) {
        int cap = loc->attr28.Get();
        int count = loc->GetItemCount();
        if ((count >= cap && count != cap) || count == cap) {
            ip->inventoryFullFlag = 1;
        }
    }

    if (((unsigned char)g_inventoryFlags & 2) == 0) {
        unsigned int id;
        if (g_clientExoApp == 0) {
            id = 0xffffffff;
        } else {
            id = g_clientExoApp->GetControlledCreatureId();
        }
        void* creature = g_clientExoApp->GetCreatureById(id);
        if (creature != 0) {
            ((ItemPossessor*)((char*)creature + 0x440))->RaiseInventoryAddedEvent(item);
        }
        if (((unsigned char)g_inventoryFlags & 4) == 0) {
            ip->notifications.AddItemsReceived();
        }
    }

    if (((unsigned char)g_inventoryFlags & 0x40) == 0) {
        it->attr620.vf54(1);
    }

    unsigned int ability = it->attr660.Get();
    if (ability != 200000) {
        ((CCParty*)((char*)this - 0x70))->AddItemAbilityToMembers(item);
    }
}

