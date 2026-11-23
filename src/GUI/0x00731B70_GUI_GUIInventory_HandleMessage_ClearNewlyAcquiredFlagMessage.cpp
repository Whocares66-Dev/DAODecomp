// Candidate for 0x00731B70 GUI::GUIInventory::HandleMessage_ClearNewlyAcquiredFlagMessage

#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"
namespace SmartData {
template<class T> class Attribute {
public:
    __declspec(noinline) T Get() { return *(T*)((char*)this+12); }
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void SetValue(int flag);
    int pad[3];
};
}

class CCItem {
public:
    char pad0[0x4e8];
    int locationId;
    char pad1[0x600 - 0x4ec];
    SmartData::Attribute<unsigned> stackingGroupId;
    char pad2[0x620 - 0x610];
    SmartData::Attribute<bool> newlyAcquired;
};

__forceinline bool IteratorValid(const ItemIteratorHandle& it) {
    if (it.handle) return ((ItemIteratorImpl*)it.handle)->IsValidBool();
    return false;
}
__forceinline CCItem* IteratorCurrent(const ItemIteratorHandle& it) {
    return it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0;
}
__forceinline void IteratorNext(const ItemIteratorHandle& it) {
    if(it.handle) ((ItemIteratorImpl*)it.handle)->Next();
}

class Inventory {
public:
    char pad0[8];
    SmartData::Attribute<ItemContainer*> attr8;
    SmartData::Attribute<ItemContainer*> attr18;
};

class CCParty {
public:
    char pad0[0x20c];
    Inventory* inventory;
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

struct ClearMsg {
    int unk0;
    unsigned int itemId;
};

namespace GUI {
class GUIInventory {
public:
    bool HandleMessage_ClearNewlyAcquiredFlagMessage(ClearMsg* msg);
};
}

// FUNCTION: 0x00731B70
bool GUI::GUIInventory::HandleMessage_ClearNewlyAcquiredFlagMessage(ClearMsg* msg)
{
    CCItem* item = (CCItem*)g_clientExoApp->GetItemById(msg->itemId);
    if (item != 0) {
        item->newlyAcquired.SetValue(0);
        int v6 = (int)item->stackingGroupId.Get();
        Inventory* inv = g_clientExoApp->GetParty()->inventory;
        int loc = item->locationId;
        if (loc == (int)inv->attr8.Get()) {
            ItemIteratorHandle it((ItemContainer*)inv->attr8.Get());
            while (IteratorValid(it)) {
                if ((int)IteratorCurrent(it)->stackingGroupId.Get() == v6)
                    IteratorCurrent(it)->newlyAcquired.SetValue(0);
                IteratorNext(it);
            }
        } else {
            if (loc != (int)inv->attr18.Get())
                return true;
            ItemIteratorHandle it2((ItemContainer*)inv->attr18.Get());
            while (IteratorValid(it2)) {
                if ((int)IteratorCurrent(it2)->stackingGroupId.Get() == v6)
                    IteratorCurrent(it2)->newlyAcquired.SetValue(0);
                IteratorNext(it2);
            }
        }
    }
    return true;
}
