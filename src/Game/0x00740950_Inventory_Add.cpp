#include "ItemMove.h"
namespace SmartData {
template<class T> class Attribute {
public:
    __declspec(noinline) T Get() const;
    __declspec(noinline) const T& GetAddress() const { return *(T*)((char*)this + 12); }
    int pad[4];
};
}
class Money { public: void Add(int amount); };
class Item {
public:
    virtual void vf00(int flag);
    char pad4[0x2c0];
    unsigned char isPlot;
    char pad2c5[0x19f];
    unsigned short type;
    inline unsigned short GetType() const { return type; }
    char pad466[0x86];
    SmartData::Attribute<int> attr4ec;
    char pad4fc[0xf4];
    SmartData::Attribute<int> attr5f0;
    char pad600[0x70];
    SmartData::Attribute<int> attr670;
};
class CCParty { public: int pad0; SmartData::Attribute<int> attr4; };
class CClientExoApp { public: CCParty* GetParty(); };
extern CClientExoApp* g_clientExoApp;
// The verified ItemLocation declaration exposes only its static helper.
// This view describes the inventory's polymorphic location interface.
class InventoryLocation {
public:
    virtual ~InventoryLocation();
    virtual ItemMove Add(Item* item, const ItemLocationKey& location);
    int ownerId;
};
class Inventory : public InventoryLocation {
public:
    SmartData::Attribute<InventoryLocation*> backpack;
    SmartData::Attribute<InventoryLocation*> plotItems;
    SmartData::Attribute<Money*> money;
    void LearnRecipe(int recipe);
    __forceinline bool IsPartyOwner() { int owner = ownerId; CCParty* party = g_clientExoApp->GetParty(); return owner == party->attr4.Get(); }
    ItemMove Add(Item* item, const ItemLocationKey& location);
};
#pragma strict_gs_check(on)
// FUNCTION: 0x00740950
ItemMove Inventory::Add(Item* item, const ItemLocationKey& location)
{
    ItemMove result;
    if (item != 0) {
        if (item->isPlot != 0) {
            result.operator=(&plotItems.GetAddress()->Add(item, location));
        }
        else if (item->GetType() == 0x11 && IsPartyOwner()) {
            money.GetAddress()->Add(item->attr5f0.Get());
            item->vf00(1);
            result.item = 0;
            result.success = 1;
            result.itemChanged = 1;
        }
        else if (item->attr4ec.Get() == 0x6c) {
            LearnRecipe(item->attr670.Get());
            item->vf00(1);
            result.item = 0;
            result.success = 1;
            result.itemChanged = 1;
        }
        else {
            result.operator=(&backpack.GetAddress()->Add(item, location));
        }
    }
    return result;
}
