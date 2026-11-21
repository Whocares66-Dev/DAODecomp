#include <windows.h>

namespace SmartData {
class IndexedMemberLookup; class IndexedPointerMemberLookup; class PointerMemberLookup; class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class Lookup=NoMemberLookup, class Storage=InternalStorage, class Notification=ObserverNotification, int N=4> class Attribute {
public:
    T Get();
    T& GetAddress_0xC();
    int pad[N];
};
}

namespace Gff4 {
class BlockRef {
public:
    bool HasField(unsigned int id);
    void GetStructFieldRef(void* out, unsigned int id);
    void ResizeList(unsigned count);
    void SetListElementDword(int index, int* value);
    int pad[3];
};
}

void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int unk0; T* begin; T* end;
    __forceinline unsigned Size() const { return begin == 0 ? 0 : end - begin; }
    __forceinline T& At(unsigned i) const {
        if (i < Size()) { if (!(i < Size())) _invalid_parameter_noinfo(); return begin[i]; }
        return s_default;
    }
};
}
typedef ECBase::ECDynArray<SmartData::Attribute<int> > RecipeArray;

class Stub {
public:
    void* GetAddress_0xC();
    int pad[7];
};

class Backpack {
public:
    virtual ~Backpack();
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
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void Save(void* structure);
};

class PlotItems {
public:
    virtual ~PlotItems();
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
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void Save(void* structure);
};

class Money {
public:
    virtual ~Money();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void Save(void* structure);
};

class ItemLocation {
public:
    virtual ~ItemLocation();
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
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    int ownerId;
};

class Inventory : public ItemLocation {
public:
    virtual void Save(void* structure);
    void SaveRecipeList(Gff4::BlockRef& outRef);
    SmartData::Attribute<Backpack*> backpack;
    SmartData::Attribute<PlotItems*> plotItems;
    SmartData::Attribute<Money*> money;
    SmartData::Attribute<RecipeArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 7> craftingRecipes;
};

// FUNCTION: 0x0073FC70
void Inventory::Save(void* structure)
{
    backpack.Get()->Save(structure);
    plotItems.Get()->Save(structure);
    money.Get()->Save(structure);
    Gff4::BlockRef* blk = reinterpret_cast<Gff4::BlockRef*>(structure);
    if (!blk->HasField(0x3f63))
        return;
    Gff4::BlockRef outRef;
    blk->GetStructFieldRef(&outRef, 0x3f63);
    if (outRef.pad[0] == 0)
        return;
    RecipeArray* rec = &craftingRecipes.GetAddress_0xC();
    SmartData::Attribute<int>* first = rec->begin;
    unsigned int n;
    if (first == 0)
        n = 0;
    else
        n = rec->end - first;
    outRef.ResizeList(n);
    unsigned int k = 0;
    while (k < n) {
        int v = rec->At(k).Get();
        outRef.SetListElementDword(k, &v);
        ++k;
    }

}

