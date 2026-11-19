namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int unk0;
};
}

class CCParty;

class ItemPossessor {
public:
    virtual ~ItemPossessor();
    virtual void * FindItemByTag(void*tag) = 0;
    virtual void * TakeItemsByTag(void*outRecord, void*tag, int count);
    virtual int CountItemsByTag(void*tag);
    virtual void SendInventoryFullTelemetry(bool *added);
    virtual int unk14() = 0;
    virtual void * GetItemLocation() = 0;
    virtual void OnItemAdded(void*item);
    virtual void OnItemRemoved(void*item);
    void RaiseInventoryRemovedEvent(void*item);
};

class CClientExoApp {
public:
    int GetControlledCreatureId();
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    int pad0[0x70 / 4];
    void RemoveItemAbilityFromMembers(void* item);
    void OnItemRemoved(void* item);
};

// FUNCTION: 0x00631470
void CCParty::OnItemRemoved(void* item)
{
    ((ItemPossessor*)this)->ItemPossessor::OnItemRemoved(item);
    unsigned int id;
    if (g_clientExoApp == 0) {
        id = 0xffffffff;
    } else {
        id = g_clientExoApp->GetControlledCreatureId();
    }
    int creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        ((ItemPossessor*)(creature + 0x440))->RaiseInventoryRemovedEvent(item);
    }
    unsigned int ability = ((SmartData::Attribute*)((char*)item + 0x660))->Get();
    if (ability != 200000) {
        ((CCParty*)((char*)this - 0x70))->RemoveItemAbilityFromMembers(item);
    }
}
