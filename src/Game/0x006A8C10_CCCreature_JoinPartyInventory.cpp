namespace std {
template<class T> struct vector {
    void* storage[4];
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
struct wstring {
    wchar_t buf[8];
    int pad[3];
    ~wstring();
};
}

class ItemMove {
public:
    int success;
    int pad4[6];
    void* item;
    std::vector<void*> displaced;
    int pad30[5];
    std::wstring wtext;
    ~ItemMove();
};

class Stub {
public:
    void* GetAddress_0xC();
};

class Money;

namespace SmartData {
template<class T> class Attribute {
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
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetOwnerValue(void* value);  // slot 21 (+0x54)
    T Get();
};
}

class Money {
public:
    char pad0[0x90];
    SmartData::Attribute<int> total;  // 0x90
    void Add(int amount);
};

class Inventory;
class ItemLocation {
public:
    static ItemMove MoveAllItems(Inventory* from, Inventory* to);
};

class Inventory {
public:
    virtual ~Inventory();
    char pad0[0x28 - 4];
    SmartData::Attribute<Money*> money;  // 0x28
};

class CCCreature {
public:
    char pad0[0xBF0];
    SmartData::Attribute<Inventory*> inventory;  // 0xBF0
    void JoinPartyInventory(Inventory* partyInventory);
};

extern unsigned int g_inventoryFlags;

__declspec(noinline) void* Stub::GetAddress_0xC() { return (char*)this + 12; }

// FUNCTION: 0x006A8C10
void CCCreature::JoinPartyInventory(Inventory* partyInventory)
{
    Inventory* cur = inventory.Get();
    if (cur != partyInventory)
    {
        struct FlagGuard {
            unsigned int saved;
            __forceinline FlagGuard() { saved = g_inventoryFlags; g_inventoryFlags |= 2; }
            __forceinline ~FlagGuard() { g_inventoryFlags = saved; }
        } guard;
        ItemMove move = ItemLocation::MoveAllItems(cur, partyInventory);
        Money* m = cur->money.Get();
        int amount = m->total.Get();
        (*(Money**)((Stub*)((char*)partyInventory + 0x28))->GetAddress_0xC())->Add(amount);
        inventory.SetOwnerValue(partyInventory);
        delete cur;
    }
}

