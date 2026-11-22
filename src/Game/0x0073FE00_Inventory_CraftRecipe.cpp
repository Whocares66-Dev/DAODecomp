#include <new>
#include "CRules.h"  // verified class header (tools/adopt.py)
#define STDWSTRING_GS_BUFFER
#define ITEMMOVE_EXTERNAL_LOCATION_TYPES
#include <ItemMove.h>

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
struct IndexedMemberLookup;
struct IndexedPointerMemberLookup;
template<class T, class L = NoMemberLookup, class S = InternalStorage, class O = ObserverNotification>
class Attribute {
public:
    __declspec(noalias) Attribute(const T&) throw();
    ~Attribute();
    T Get();
    int pad[4];
};
}
class CResRef;
class CCItem {
public:
    virtual ~CCItem();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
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
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void ForScript_DestroyObject(int);
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual void vf1B0();
    virtual void vf1B4();
    virtual void vf1B8();
    virtual void vf1BC();
    virtual int LoadTemplate(const CResRef&, bool, void*);
    CCItem(int id, int baseItem);
    bool IsStackable();
    char pad04[0x220 - 4];
    std::wstring templateName;
    char pad23C[0x5f0 - 0x23c];
    SmartData::Attribute<int> stackSize;
    char pad600[0x700 - 0x600];
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual ItemMove Add(CCItem*, const ItemLocationKey&);
    virtual ItemMove Remove(CCItem*, int);
    int CountByTag(const std::wstring&);
    CCItem* FindByTag(const std::wstring&);
    ItemMove AddItemFindingPlace(CCItem*);
    unsigned ownerId;
};
class Backpack : public ItemLocation {};
class PlotItems;
class Money;
class CResRef {
public:
    CResRef(const std::wstring&);
    int data[17];
};



extern CRules* g_rules;
typedef SmartData::Attribute<int> IntAttr;
typedef ECBase::ECDynArray<IntAttr> RecipeArray;
namespace SmartData {
template<> class Attribute<RecipeArray, IndexedMemberLookup> {
public:
    RecipeArray* GetAddress() throw();
    int pad[7];
};
}
class Inventory : public ItemLocation {
public:
    SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup> backpack;
    SmartData::Attribute<PlotItems*> plotItems;
    SmartData::Attribute<Money*> money;
    SmartData::Attribute<RecipeArray, SmartData::IndexedMemberLookup> craftingRecipes;
    CCItem* CraftRecipe(int recipe);
};

// FUNCTION: 0x0073FE00
CCItem* Inventory::CraftRecipe(int recipe)
{
    int counts[4];
    bool missing;
    {
        IntAttr key(recipe);
        missing = !craftingRecipes.GetAddress()->Contains(key);
    }

    if (!missing) {
        C2DASource* table = g_rules->gdaStore->FindTable(0x90);
        if (table) {
            table->GetIntByRowId(recipe, 0xf0bbe6cd, &counts[0]);
            table->GetIntByRowId(recipe, 0xdb96b50e, &counts[1]);
            table->GetIntByRowId(recipe, 0xc28d844f, &counts[2]);
            table->GetIntByRowId(recipe, 0x8dcc1288, &counts[3]);

            std::wstring tags[4];
            table->GetStringByRowId(recipe, 0xaa61c415, &tags[0]);
            table->GetStringByRowId(recipe, 0x814c97d6, &tags[1]);
            table->GetStringByRowId(recipe, 0x9857a697, &tags[2]);
            table->GetStringByRowId(recipe, 0xd7163050, &tags[3]);

            ItemLocation* loc = backpack.Get();
            for (unsigned i = 0; i < 4; ++i) {
                if (counts[i] > 0 && loc->CountByTag(tags[i]) < counts[i])
                    return 0;
            }

            {
                std::wstring name;
                table->GetStringByRowId(recipe, 0x781ea8e1, &name);
                CCItem* item = new CCItem(-1, 0);
                if (item) {
                    int loaded;
                    {
                        CResRef ref(name);
                        loaded = item->LoadTemplate(ref, false, 0);
                    }
                    if (!loaded) {
                        delete item;
                        return 0;
                    }

                    item->templateName = name;
                    for (unsigned j = 0; j < 4; ++j) {
                        int remaining = counts[j];
                        while (remaining > 0) {
                            CCItem* ingredient = loc->FindByTag(tags[j]);
                            if (!ingredient)
                                break;

                            if (ingredient->IsStackable()) {
                                int take = ingredient->stackSize.Get();
                                if (take >= remaining)
                                    take = remaining;
                                if (take)
                                    remaining -= take;
                                ItemMove move = loc->Remove(ingredient, take);
                                if (move.item)
                                    move.item->ForScript_DestroyObject(0);
                            } else {
                                --remaining;
                                ItemMove move = loc->Remove(ingredient, -1);
                                if (move.item)
                                    move.item->ForScript_DestroyObject(0);
                            }
                        }
                    }
                    loc->AddItemFindingPlace(item);
                    return item;
                }
            }
        }
    }
    return 0;
}
