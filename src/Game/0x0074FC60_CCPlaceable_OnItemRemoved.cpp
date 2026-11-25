#include "SmartData/Attribute.h"
#include "ItemPossessor.h"  // verified class header (tools/adopt.py)
class CCParty;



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
        unsigned int itemId = ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)item + 4))->Get();
        party->ForgetStoredItem(itemId);
    }
    ((CCPlaceable*)((char*)this - 0x440))->HandleEmptiedContainer();
}
