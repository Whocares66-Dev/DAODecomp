#define STDWSTRING_GS_BUFFER
#define wstring LocTextStorage
#define LOCSTRING_GETTEXT_VOID
// ItemMove.h declares the static placement operation but not its removal
// counterpart. Append that member declaration locally without changing layout.
#define MoveItemFindingPlace(item, dest) MoveItemFindingPlace(item, dest); ItemMove RemoveItemFromItsLocation_stdcall(void* itemPtr, int count)
#include "ItemMove.h"
#undef MoveItemFindingPlace
#undef wstring
#include "GUI/InvokeCallbackMessage.h"

// The callback header models a string as a prefix plus two words.
struct CallbackString : std::wstring {
    int tail[2];
    CallbackString(const wchar_t* s) : std::wstring(s) {}
};

namespace SmartData {
class Attribute {
public:
    V10(0) V10(1) V(20)
    virtual void Set(int value);
    int Get();
    int pad[3];
};
}

class StoreItem : public CCItem {
public:
    int pad0[(0x5c0 - sizeof(CCItem)) / 4];
    SmartData::Attribute attr5c0;
    int pad1[(0x650 - 0x5c0 - sizeof(SmartData::Attribute)) / 4];
    SmartData::Attribute attr650;
};

class Stub {
public:
    unsigned char GetByte_0xC();
    void** GetAddress_0xC();
};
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
    std::LocTextStorage unk1CC;
    char pad1[0x444 - 0x1e8];
    SmartData::Attribute inventory;
    SmartData::Attribute markUp;
    SmartData::Attribute markDown;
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

__declspec(noinline) void** Stub::GetAddress_0xC() { return (void**)((char*)this + 12); }

// FUNCTION: 0x007ECF00
unsigned char Store::BuyItem(void* creature, void* item, int count)
{
    if (creature && item) {
        int price = GetBuyPrice(item, count);
        SmartData::Attribute* attrBF0 = (SmartData::Attribute*)((char*)creature + 0xbf0);
        int lim = attrBF0->Get();
        lim += 0x28;
        lim = ((SmartData::Attribute*)lim)->Get();
        if (price <= ((SmartData::Attribute*)(lim + 0x90))->Get()) {
            InventoryFlagGuard guard;
            int stock = ((SmartData::Attribute*)((char*)item + 0x5c0))->Get();
            ItemMove removed = ((ItemLocation*)((char*)this + 0x440))->RemoveItemFromItsLocation_stdcall(item, count);
            if (removed.success) {
                static_cast<StoreItem*>(removed.item)->attr650.Set(0);
                if (stock == 2) static_cast<StoreItem*>(removed.item)->attr5c0.Set(0); else static_cast<StoreItem*>(removed.item)->attr5c0.Set(1);
                removed = &ItemLocation::MoveItemFindingPlace(removed.item, (ItemLocation*)attrBF0->Get());
                if (removed.success) {
                    if (money != -1) money += price;
                    Stub* s = (Stub*)(attrBF0->Get() + 0x28);
                    ((Money*)*s->GetAddress_0xC())->Subtract(price);
                } else {
                    if (((Stub*)((char*)item + 0x650))->GetByte_0xC()) {
                        removed.item->ForScript_DestroyObject(0);
                    } else {
                        static_cast<StoreItem*>(removed.item)->attr5c0.Set(stock);
                        ItemLocation::MoveItemFindingPlace(removed.item, (ItemLocation*)inventory.Get());
                    }
                    CallbackString ec(L"Store.FlashFullOverlay");
                    CallbackString st(L"Store");
                    Messages::Send(&GUI::InvokeCallbackMessage(&st, &ec, (std::wstring*)removed.message.GetText()), g_clientExoApp->GetGUISystem());
                }
            }
            return removed.success;
        }
    }
    return false;
}
