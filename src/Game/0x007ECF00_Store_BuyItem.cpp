#include "ItemMove.h"
#include "ItemPossessor.h"
#include "CCItem.h"
#include "GUI/InvokeCallbackMessage.h"

#include "Stub.h"
class Money {
public:
    void Subtract(int amount);
};
namespace Messages {
bool __cdecl Send(void* param_1, void* param_2);
}
class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
    __forceinline void* GetGUISystem() { return guiSystem; }
};
extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;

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
    int LoadTemplate(void* resref, bool skipItems, int unused);
    int pad0[(0x1cc - 4) / 4];
    ECBase::ECString unk1CC;
    char pad1[0x444 - 0x1e8];
    SmartData::Attribute<ItemLocation*> inventory;
    SmartData::Attribute<int> markUp;
    SmartData::Attribute<int> markDown;
    int money;
    int maxBuyPrice;
    int GetBuyPrice(void* item, int count);
    unsigned char BuyItem(void* creature, void* item, int count);
};

struct InventoryFlagGuard {
    unsigned saved;
    InventoryFlagGuard() { saved = g_inventoryFlags; g_inventoryFlags |= 0x404; }
    ~InventoryFlagGuard() { g_inventoryFlags = saved; }
};


__declspec(noinline) void* Stub::GetAddress_0xC() { return (char*)this + 12; }

// FUNCTION: 0x007ECF00
unsigned char Store::BuyItem(void* creature, void* item, int count)
{
    if (creature && item) {
        int price = GetBuyPrice(item, count);
        SmartData::Attribute<ItemLocation*>* attrBF0 = (SmartData::Attribute<ItemLocation*>*)((char*)creature + 0xbf0);
        int lim = (int)attrBF0->Get();
        lim += 0x28;
        lim = ((SmartData::Attribute<int>*)lim)->Get();
        if (price <= ((SmartData::Attribute<int>*)(lim + 0x90))->Get()) {
            InventoryFlagGuard guard;
            int stock = ((SmartData::Attribute<int>*)((char*)item + 0x5c0))->Get();
            ItemMove removed = ((ItemPossessor*)((char*)this + 0x440))->RemoveItemFromItsLocation(item, count);
            if (removed.success) {
                removed.item->infiniteStock.Set(false);
                if (stock == 2) removed.item->storeFlag.Set(0); else removed.item->storeFlag.Set(1);
                removed = ItemLocation::MoveItemFindingPlace(removed.item, attrBF0->Get());
                if (removed.success) {
                    if (money != -1) money += price;
                    Stub* s = (Stub*)((char*)attrBF0->Get() + 0x28);
                    (*(Money**)s->GetAddress_0xC())->Subtract(price);
                } else {
                    if (((Stub*)((char*)item + 0x650))->GetByte_0xC()) {
                        removed.item->ForScript_DestroyObject(0);
                    } else {
                        removed.item->storeFlag.Set(stock);
                        ItemLocation::MoveItemFindingPlace(removed.item, inventory.Get());
                    }
                    Messages::Send(&GUI::InvokeCallbackMessage(L"Store", L"Store.FlashFullOverlay", *(ECBase::ECString*)removed.message.GetText()), g_clientExoApp->GetGUISystem());
                }
            }
            return removed.success;
        }
    }
    return false;
}
