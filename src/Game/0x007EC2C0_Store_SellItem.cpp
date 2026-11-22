// Candidate for 0x007EC2C0 Store::SellItem. Check: python tools/daocheck.py <this file>
#define STDWSTRING_GS_BUFFER
// Supply the removal operation omitted by the shared ItemLocation declaration.
// The extra static declaration is unused; the instance method retains its ABI.
#define MoveItemFindingPlace(a, b) MoveItemFindingPlace(a, b); ItemMove RemoveItemFromItsLocation_stdcall(void* item, int count); static ItemMove MoveItemFindingPlaceUnused(a, b)
#include <ItemMove.h>
#undef MoveItemFindingPlace

namespace SmartData {
class Attribute {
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
    virtual void vf54(int v);
    int Get();
    int pad[3];
};
}

class Money {
public:
    void Add(int amount);
};

class Stub {
public:
    void* GetAddress_0xC();
};

class Store {
public:
    virtual ~Store();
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
    virtual void vf54();
    virtual void vf58();
    virtual int ReadFields(void* gff, void* structRef, unsigned int flags);
    int GetSellPrice(void* item, int arg3);
    bool WillBuy(void* item, int unused, int arg3);
    bool SellItem(void* creature, void* item, int count);
    int pad0[(0x440 - 0x04) / 4];
    ItemLocation location;
    SmartData::Attribute inventory;
    int pad1[8];
    int money;
    int maxBuyPrice;
};

extern unsigned int g_inventoryFlags;
extern unsigned int __security_cookie;

struct InventoryFlagGuard { unsigned int saved; InventoryFlagGuard() { saved = g_inventoryFlags; g_inventoryFlags |= 0x400; } ~InventoryFlagGuard() { g_inventoryFlags = saved; } };

__declspec(noinline) void* Stub::GetAddress_0xC() { return (char*)this + 12; }

// FUNCTION: 0x007EC2C0
bool Store::SellItem(void* creature, void* item, int count)
{
    if (creature != 0 && item != 0) {
        if (WillBuy(item, (int)creature, count)) {
            InventoryFlagGuard guard;
            int price = GetSellPrice(item, count);
            int cls = ((SmartData::Attribute*)((char*)item + 0x5c0))->Get();
            ItemMove removed = location.RemoveItemFromItsLocation_stdcall(item, count);
            if (removed.success != 0) {
                if (cls == 1) ((SmartData::Attribute*)((char*)removed.item + 0x5c0))->vf54(0);
                else ((SmartData::Attribute*)((char*)removed.item + 0x5c0))->vf54(2);
                {
                    ItemLocation* dest = (ItemLocation*)inventory.Get();
                    removed.operator=((void*)&ItemLocation::MoveItemFindingPlace(removed.item, dest));
                }
                if (removed.success != 0) {
                    if (money != -1) {
                        money = money - price;
                    }
                    char* attr = (char*)((SmartData::Attribute*)((char*)creature + 0xbf0))->Get();
                    attr += 0x28;
                    ((Money*)(*(void**)((Stub*)attr)->GetAddress_0xC()))->Add(price);
                    inventory.vf24();
                } else {
                    ItemLocation* pv = (ItemLocation*)((SmartData::Attribute*)((char*)creature + 0xbf0))->Get();
                    ItemLocation::MoveItemFindingPlace(removed.item, pv);
                    ((SmartData::Attribute*)((char*)removed.item + 0x5c0))->vf54(cls);
                }
            }
            return *(bool*)&removed.success;
        }
    }
    return false;
}
