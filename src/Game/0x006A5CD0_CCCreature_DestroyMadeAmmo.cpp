// Candidate for 0x006A5CD0 CCCreature::DestroyMadeAmmo.

extern int g_inventoryFlags;

class CGameObject;

class Stub {
public:
    unsigned char GetByte_0xC();
};

class ItemMove {
public:
    unsigned char success;     // +0
    char pad0[0x1b];
    CGameObject* item;         // +0x1c
    char pad1[0x60 - 0x20];
    ~ItemMove();
};

struct SlotKey;

class ItemLocation {
public:
    CGameObject* GetItemAt(SlotKey* key);
    static ItemMove RemoveItemFromItsLocation(CGameObject* item, int count);
};

struct ItemSlot {
    int type, index;
    __forceinline ItemSlot(int t, int i) { type = t; index = i; }
};

struct SlotKey {
    int a, b;
    ItemSlot slot;
    int c, d;
    __forceinline SlotKey(const ItemSlot& s) : slot(s) { a = 0; b = 0; c = -1; d = -1; }
};

namespace SmartData {
class Attribute {
public:
    ItemLocation* Get();
};
}

class CGameObject {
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
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void ForScript_DestroyObject(int param_1);  // slot 102 (+0x198)
    char pad0[0x5d0 - 4];
    Stub made;                                          // +0x5d0
};

class CCCreature {
public:
    char pad0[0xBE0];
    SmartData::Attribute equipment;  // 0xBE0
    void DestroyMadeAmmo(int weaponSet);
};

// FUNCTION: 0x006A5CD0
void CCCreature::DestroyMadeAmmo(int weaponSet)
{
    if (g_inventoryFlags & 0x200)
        return;
    SlotKey key(ItemSlot(2, weaponSet));
    CGameObject* item = equipment.Get()->GetItemAt(&key);
    if (item != 0 && item->made.GetByte_0xC() != 0)
    {
        ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, 1);
        if (move.success == 1)
        {
            move.item->ForScript_DestroyObject(0);
        }
    }
}
