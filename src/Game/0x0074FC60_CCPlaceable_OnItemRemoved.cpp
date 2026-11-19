class CCParty;

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int unk0;
};
}

class ItemRepository {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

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
};

class CCParty {
public:
    void ForgetStoredItem(unsigned int itemId);
};

// keeps its own CCPlaceable: C2259 'ItemPossessor' : cannot instantiate abstract class
class CCPlaceable {
public:
    int pad0[0x238 / 4];
    ItemRepository inventory;
    void HandleEmptiedContainer();
    void OnItemRemoved(void* item);
};

// FUNCTION: 0x0074FC60
void CCPlaceable::OnItemRemoved(void* item)
{
    ((ItemPossessor*)this)->ItemPossessor::OnItemRemoved(item);
    inventory.vf24();
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        unsigned int itemId = ((SmartData::Attribute*)((char*)item + 4))->Get();
        party->ForgetStoredItem(itemId);
    }
    ((CCPlaceable*)((char*)this - 0x440))->HandleEmptiedContainer();
}
