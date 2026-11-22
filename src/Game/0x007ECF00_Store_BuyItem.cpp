namespace std {
struct wstring {
    union { wchar_t buf[8]; void* ptr; };
    int pad[3];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
template<class T> struct ECDynArray {
    void* storage[4];
    void* operator=(void* other);
};
}

struct KeyHead {
    int index;
    int group;
};
struct KeyTail {
    int slot;
    int set;
    int field10;
    int field14;
};
struct ItemLocationKey {
    KeyHead head;
    KeyTail tail;
};

class CCItem;

class LocString {
public:
    unsigned char resolved;
    unsigned stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
    void* GetText();
};

namespace SmartData {
class Attribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void Set(int value);
    int Get();
    int pad[3];
};
}

class CCItem {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E(); virtual void vf1F();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf2A(); virtual void vf2B();
    virtual void vf2C(); virtual void vf2D(); virtual void vf2E(); virtual void vf2F();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf3A(); virtual void vf3B();
    virtual void vf3C(); virtual void vf3D(); virtual void vf3E(); virtual void vf3F();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf4A(); virtual void vf4B();
    virtual void vf4C(); virtual void vf4D(); virtual void vf4E(); virtual void vf4F();
    virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53();
    virtual void vf54(); virtual void vf55(); virtual void vf56(); virtual void vf57();
    virtual void vf58(); virtual void vf59(); virtual void vf5A(); virtual void vf5B();
    virtual void vf5C(); virtual void vf5D(); virtual void vf5E(); virtual void vf5F();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63();
    virtual void vf64(); virtual void vf65(); virtual void ForScript_DestroyObject(int param_1); virtual void vf67();
    virtual void vf68(); virtual void vf69(); virtual void vf6A(); virtual void vf6B();
    virtual void vf6C(); virtual void vf6D(); virtual void vf6E(); virtual void vf6F();
    virtual void vf70(); virtual void vf71(); virtual void vf72(); virtual void vf73();
    virtual void vf74(); virtual void vf75(); virtual void vf76(); virtual void vf77();
    virtual void vf78(); virtual void vf79(); virtual void vf7A(); virtual void vf7B();
    virtual void vf7C(); virtual void vf7D(); virtual void vf7E(); virtual void vf7F();
    virtual void vf80(); virtual void vf81(); virtual void vf82(); virtual void vf83();
    virtual void vf84(); virtual void vf85(); virtual void vf86(); virtual void vf87();
    virtual void vf88(); virtual void vf89(); virtual void vf8A(); virtual void vf8B();
    virtual void vf8C(); virtual void vf8D(); virtual void vf8E(); virtual void vf8F();
    virtual void vf90(); virtual void vf91(); virtual void vf92(); virtual void vf93();
    virtual void vf94(); virtual void vf95(); virtual void vf96(); virtual void vf97();
    virtual void vf98(); virtual void vf99(); virtual void vf9A(); virtual void vf9B();
    virtual void vf9C(); virtual void vf9D(); virtual void vf9E(); virtual void vf9F();
    virtual void vfA0(); virtual void vfA1(); virtual void vfA2(); virtual void vfA3();
    virtual void vfA4(); virtual void vfA5(); virtual void vfA6(); virtual void vfA7();
    virtual void vfA8(); virtual void vfA9(); virtual void vfAA(); virtual void vfAB();
    virtual void vfAC(); virtual void vfAD(); virtual void vfAE(); virtual void vfAF();
    virtual void vfB0(); virtual void vfB1(); virtual void vfB2(); virtual void vfB3();
    virtual void vfB4(); virtual void vfB5(); virtual void vfB6(); virtual void vfB7();
    virtual void vfB8(); virtual void vfB9(); virtual void vfBA(); virtual void vfBB();
    virtual void vfBC(); virtual void vfBD(); virtual void vfBE(); virtual void vfBF();
    virtual void vfC0(); virtual void vfC1(); virtual void vfC2(); virtual void vfC3();
    virtual void vfC4(); virtual void vfC5(); virtual void vfC6(); virtual void vfC7();
    virtual void vfC8(); virtual void vfC9(); virtual void vfCA(); virtual void vfCB();
    virtual void vfCC(); virtual void vfCD(); virtual void vfCE(); virtual void vfCF();
    virtual void vfD0(); virtual void vfD1(); virtual void vfD2(); virtual void vfD3();
    virtual void vfD4(); virtual void vfD5(); virtual void vfD6(); virtual void vfD7();
    virtual void vfD8(); virtual void vfD9(); virtual void vfDA(); virtual void vfDB();
    virtual void vfDC(); virtual void vfDD(); virtual void vfDE(); virtual void vfDF();
    virtual void vfE0(); virtual void vfE1(); virtual void vfE2(); virtual void vfE3();
    virtual void vfE4(); virtual void vfE5(); virtual void vfE6(); virtual void vfE7();
    virtual void vfE8(); virtual void vfE9(); virtual void vfEA(); virtual void vfEB();
    virtual void vfEC(); virtual void vfED(); virtual void vfEE(); virtual void vfEF();
    virtual void vfF0(); virtual void vfF1(); virtual void vfF2(); virtual void vfF3();
    virtual void vfF4(); virtual void vfF5(); virtual void vfF6(); virtual void vfF7();
    virtual void vfF8(); virtual void vfF9(); virtual void vfFA(); virtual void vfFB();
    virtual void vfFC(); virtual void vfFD(); virtual void vfFE(); virtual void vfFF();
    int pad0[(0x5c0 - 4 - 0) / 4 - 0];
    SmartData::Attribute attr5c0;
    int pad1[(0x650 - 0x5c0 - 0x10) / 4];
    SmartData::Attribute attr650;
};

class ItemMove {
public:
    unsigned char success;
    char key[24];
    CCItem* item;
    ECBase::ECDynArray<void*> displaced;
    unsigned char itemChanged;
    int count;
    LocString message;
    void* operator=(const ItemMove& other);
    ~ItemMove();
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

class ItemLocation {
public:
    ItemMove RemoveItemFromItsLocation_stdcall(void* item, int count);
    static ItemMove __cdecl MoveItemFindingPlace(void* item, ItemLocation* dest);
};

namespace GUI {
class InvokeCallbackMessage {
public:
    InvokeCallbackMessage(std::wstring* movie, std::wstring* function, void* argument);
    ~InvokeCallbackMessage();
    int storage[22];
};
}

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
    std::wstring unk1CC;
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
                removed.item->attr650.Set(0);
                if (stock == 2) removed.item->attr5c0.Set(0); else removed.item->attr5c0.Set(1);
                removed = ItemLocation::MoveItemFindingPlace(removed.item, (ItemLocation*)attrBF0->Get());
                if (removed.success) {
                    if (money != -1) money += price;
                    Stub* s = (Stub*)(attrBF0->Get() + 0x28);
                    ((Money*)*s->GetAddress_0xC())->Subtract(price);
                } else {
                    if (((Stub*)((char*)item + 0x650))->GetByte_0xC()) {
                        removed.item->ForScript_DestroyObject(0);
                    } else {
                        removed.item->attr5c0.Set(stock);
                        ItemLocation::MoveItemFindingPlace(removed.item, (ItemLocation*)inventory.Get());
                    }
                    std::wstring ec(L"Store.FlashFullOverlay");
                    std::wstring st(L"Store");
                    Messages::Send(&GUI::InvokeCallbackMessage(&st, &ec, removed.message.GetText()), g_clientExoApp->GetGUISystem());
                }
            }
            return removed.success;
        }
    }
    return false;
}
