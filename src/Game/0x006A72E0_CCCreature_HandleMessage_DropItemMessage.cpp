// Candidate for 0x006A72E0 CCCreature::HandleMessage_DropItemMessage.

class CCItem {
public:
    virtual ~CCItem();
};

class CCCreatureStats {
public:
    void UpdateQuickbarUsable();
};

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class ItemMove {
public:
    unsigned char success;   // 0x00
    int pad0[6];             // 0x04 - 0x1B
    CCItem* item;            // 0x1C
    char pad1[0x60 - 0x20];
    ~ItemMove();
};

class ItemLocation {
public:
    static ItemMove RemoveItemFromItsLocation(CCItem* item, int count);
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
extern int g_inventoryFlags;

class CCCreature {
public:
    char pad0[0x7C4];
    SmartData::Attribute stats;   // 0x7C4
    bool HandleMessage_DropItemMessage(unsigned int* msg);
};

class InventoryFlagsScope {
public:
    int saved;
    InventoryFlagsScope(int bits) : saved(g_inventoryFlags) { g_inventoryFlags |= bits; }
    ~InventoryFlagsScope() throw() { g_inventoryFlags = saved; }
};

// FUNCTION: 0x006A72E0
bool CCCreature::HandleMessage_DropItemMessage(unsigned int* msg)
{
    CCItem* item = static_cast<CCItem*>(g_clientExoApp->GetItemById(msg[1]));
    if (item != 0)
    {
        InventoryFlagsScope scope(0x400);
        ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, -1);
        if (move.success)
        {
            stats.Get()->UpdateQuickbarUsable();
            CCItem* old = move.item;
            if (old != 0)
            {
                delete old;
            }
            return true;
        }
    }
    return false;
}


