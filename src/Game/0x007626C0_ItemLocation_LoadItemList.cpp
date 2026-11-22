#include <windows.h>

extern unsigned int g_inventoryFlags;

// ItemMove layout from include/ItemMove.h. The shared header also defines
// incomplete CCItem and ItemLocation classes, which cannot be extended here.
#define STDWSTRING_GS_BUFFER
#include <LocString.h>
class CCItem;
class ItemLocation;
namespace std {
template<class T> struct vector {
    void* unk0; T* first; T* last; void* unkC;
    bool empty();
};
}
struct ItemLocationKey { int index, group, slot, set, field10, field14; ~ItemLocationKey() {} };
class ItemMove {
public:
    unsigned char success;
    ItemLocationKey key;
    CCItem* item;
    std::vector<void*> displaced;
    unsigned char itemChanged;
    int count;
    LocString message;
    ItemMove(const ItemMove&);
    ~ItemMove();
    void DestroyDisplacedItems();
};


namespace Gff4 {
class BlockRef {
public:
    void* a;
    int pad[2];
    void GetStructListField(void* out, unsigned int id);
    unsigned int GetListCount();
    void* GetStructListElement(void* out, unsigned int index);
    unsigned int GetRawDword(unsigned int id, const int& defaultValue);
    std::wstring GetStringById(unsigned int id, const int& defaultValue);
};
}

class CResRef {
public:
    char name[65];
    CResRef(const std::wstring& wstring);
};

class CCItem {
public:
    CCItem(int id, int baseItem);
    virtual ~CCItem();
    virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30();
    virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40();
    virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50();
    virtual void vf54(); virtual void vf58(); virtual void vf5C(); virtual void vf60();
    virtual void vf64(); virtual void vf68(); virtual void vf6C(); virtual void vf70();
    virtual void vf74(); virtual void vf78(); virtual void vf7C(); virtual void vf80();
    virtual void vf84();
    virtual void LoadFromStruct(Gff4::BlockRef* reader);
    virtual void vf8C(); virtual void vf90(); virtual void vf94(); virtual void vf98();
    virtual void vf9C(); virtual void vfA0(); virtual void vfA4(); virtual void vfA8();
    virtual void vfAC(); virtual void vfB0(); virtual void vfB4(); virtual void vfB8();
    virtual void vfBC(); virtual void vfC0(); virtual void vfC4(); virtual void vfC8();
    virtual void vfCC(); virtual void vfD0(); virtual void vfD4(); virtual void vfD8();
    virtual void vfDC(); virtual void vfE0(); virtual void vfE4(); virtual void vfE8();
    virtual void vfEC(); virtual void vfF0(); virtual void vfF4(); virtual void vfF8();
    virtual void vfFC(); virtual void vf100(); virtual void vf104(); virtual void vf108();
    virtual void vf10C(); virtual void vf110(); virtual void vf114(); virtual void vf118();
    virtual void vf11C(); virtual void vf120(); virtual void vf124(); virtual void vf128();
    virtual void vf12C(); virtual void vf130(); virtual void vf134(); virtual void vf138();
    virtual void vf13C(); virtual void vf140(); virtual void vf144(); virtual void vf148();
    virtual void vf14C(); virtual void vf150(); virtual void vf154(); virtual void vf158();
    virtual void vf15C(); virtual void vf160(); virtual void vf164(); virtual void vf168();
    virtual void vf16C(); virtual void vf170(); virtual void vf174(); virtual void vf178();
    virtual void vf17C(); virtual void vf180(); virtual void vf184(); virtual void vf188();
    virtual void vf18C(); virtual void vf190(); virtual void vf194(); virtual void vf198();
    virtual void vf19C(); virtual void vf1A0(); virtual void vf1A4(); virtual void vf1A8();
    virtual void vf1AC(); virtual void vf1B0(); virtual void vf1B4(); virtual void vf1B8();
    virtual void vf1BC(); virtual int LoadTemplate(const CResRef& res, int a, int b);
    __forceinline int LoadTemplateName(const std::wstring& name) { CResRef ref(name); return LoadTemplate(ref, 1, 0); }
    int pad0[0x47];
    float pos[3];
    int pad1[0x3d];
    std::wstring name;
    char pad2[0x700 - 0x220 - sizeof(std::wstring)];
};

class SaveLoadProxy {
public:
    void SetFlag_0x170(bool value);
};

class CClientExoApp {
public:
    char pad0[0x150];
    SaveLoadProxy* saveLoadProxy;
    CCItem* GetItemById(unsigned int id);
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;



class InventoryFlagGuard {
public:
    unsigned int saved;
    InventoryFlagGuard() : saved(g_inventoryFlags) { g_inventoryFlags |= 0x40; }
    ~InventoryFlagGuard() { g_inventoryFlags = saved; }
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual ItemMove Add(CCItem* item, const ItemLocationKey& location);
    virtual void* Remove(void* outRecord, void* item, int count);
    virtual void* RemoveByTag(void* outRecord, void* tag, int count);
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void* save_struct, unsigned int field_id);
    virtual void LoadItemList(void* structReader, unsigned int listId);
    virtual void vf1C() = 0;
    virtual void SameKey() = 0;
    virtual unsigned int GetItemByIndex(unsigned int index) = 0;
    virtual void ReAddItem(void* item);
    virtual int GetSortMode();
    virtual bool CanAdd(void* item, void* location);
    virtual bool CanRemove(void* item);
    virtual void InsertItem(void* item, void* location) = 0;
    virtual void RemoveItem(void* item) = 0;
    virtual int GetItemCount() = 0;
    virtual bool ContainsItem(unsigned int itemId) = 0;
    virtual void* GetItemAtLocation(void* location) = 0;
    virtual void* FindItemLocation(void* out, void* item) = 0;
    virtual void* FindLocationFor(void* outLocation, void* item) = 0;
    virtual void OnItemAdded();
    virtual void OnItemRemoved();
    virtual void* CreateIterator() = 0;
    virtual ItemLocationKey PositionToLocation(void* positionIn);
    virtual void* LocationToPosition(void* outVector, void* locationIn);
    unsigned int ownerId;

    void DestroyAllItems();
};

// FUNCTION: 0x007626C0
void ItemLocation::LoadItemList(void* structReader, unsigned int listId)
{
    if (*(int*)structReader != 0) {
        Gff4::BlockRef list;
        ((Gff4::BlockRef*)structReader)->GetStructListField(&list, listId);
        if (list.a != 0) {
            DestroyAllItems();
            InventoryFlagGuard guard;
            unsigned int count = list.GetListCount();
            for (unsigned int i = 0; i < count; ++i) {
                Gff4::BlockRef entry;
                list.GetStructListElement(&entry, i);
                if (entry.a != 0) {
                    unsigned int itemId = entry.GetRawDword(0x17, -1);
                    CCItem* item = g_clientExoApp->GetItemById(itemId);
                    if (item == 0) {
                        std::wstring name = entry.GetStringById(3, 0);
                        if (name.size > 0) {
                            item = new CCItem(itemId, 0);
                            if (item == 0) {
                                return;
                            }
                            if (item->LoadTemplateName(name) != 0) {
                                item->name = name;
                            } else {
                                delete item;
                                item = 0;
                                if (g_clientExoApp->GetGameMode() == 0xb) {
                                    g_clientExoApp->saveLoadProxy->SetFlag_0x170(true);
                                }
                            }
                        }
                    }
                    if (item != 0) {
                        item->LoadFromStruct(&entry);
                        __declspec(align(16)) struct { float x, y, z, w; } p;
                        p.x = item->pos[0];
                        p.y = item->pos[1];
                        p.z = item->pos[2];
                        ItemLocationKey key = PositionToLocation(&p);
                        ItemMove move = Add(item, key);
                        if (!move.displaced.empty()) {
                            move.DestroyDisplacedItems();
                        }
                    }
                }
            }
        }
    }
}

