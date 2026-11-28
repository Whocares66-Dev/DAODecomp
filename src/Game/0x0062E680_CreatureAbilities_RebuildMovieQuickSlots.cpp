// Rebuilds movie quickslot instance pointers from the active quickbar when
// dirty.

#include "ECBase/ECString.h"
#include <vector>
#include "QuickslotEntry.h"

#include "Stub.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"

void __cdecl _invalid_parameter_noinfo();

class AbilityInstance;
namespace SmartData
{
struct IndexedMemberLookup
{
};
struct PointerMemberLookup
{
};
struct InternalStorage
{
};
template <class T, class L = PointerMemberLookup, class S = InternalStorage, class N = ObserverNotification>
struct Attribute
{
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void Set(T value);
    int unk4[3];
};
} // namespace SmartData
typedef SmartData::Attribute<AbilityInstance *> AbilityAttr;

namespace SmartData
{
template <> struct Attribute<ECBase::ECDynArray<AbilityAttr>, IndexedMemberLookup>
{
    int pad[7];
};
} // namespace SmartData

namespace std
{
struct MapNode
{
    char pad0[0x10];
    QuickslotEntry *value;
};

template <class K, class V> struct map
{
    int unk0;
    MapNode *head;
    char pad1[0xc];
    struct Iter
    {
        map *container;
        MapNode *node;
    };
    Iter *find(Iter *out, int *key);
};

template <> class vector<AbilityAttr, allocator<AbilityAttr> >
{
  public:
    void *unk0;
    AbilityAttr *first;
    AbilityAttr *last;
    unsigned int size();
    __forceinline unsigned int inline_size() const
    {
        return first == 0 ? 0 : last - first;
    }
    __forceinline AbilityAttr &vec_at(unsigned int i)
    {
        if (!(i < inline_size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline AbilityAttr &at(unsigned int i)
    {
        if (i < inline_size())
            return vec_at(i);
        return ECBase::ECDynArray<AbilityAttr>::s_default;
    }
};
} // namespace std

class CreatureAbilities
{
  public:
    char pad0[0x10];
    SmartData::Attribute<ECBase::ECDynArray<AbilityAttr>, SmartData::IndexedMemberLookup> quickSlots;
    bool quickslotsDirty;
    char pad1[0x14c - 0x2d];
    std::map<int, QuickslotEntry *> quickbars[5];
    int activeQuickbar;
    AbilityInstance *FindInstance(int abilityId, ECBase::ECString *itemTag);
    void RebuildMovieQuickSlots();
};

class AbilityChains
{
  public:
    AbilityInstance *CreateAbilityInstance(int abilityId, void *unused, ECBase::ECString *itemTag, CResRef *resref);
};

// FUNCTION: 0x0062E680
void CreatureAbilities::RebuildMovieQuickSlots()
{
    if (quickslotsDirty)
    {
        std::vector<AbilityAttr> *slots = (std::vector<AbilityAttr> *)((Stub *)&quickSlots)->GetAddress_0xC();
        std::map<int, QuickslotEntry *> *volatile bar = &quickbars[activeQuickbar];
        unsigned int idx = 0;
        if (slots->size() > idx)
        {
            int off = 0;
            do
            {
                AbilityInstance *value = 0;
                int key = (int)idx;
                std::map<int, QuickslotEntry *>::Iter tmp;
                std::map<int, QuickslotEntry *>::Iter *it = bar->find(&tmp, &key);
                std::map<int, QuickslotEntry *> *owner = it->container;
                std::MapNode *node = it->node;
                struct
                {
                    std::map<int, QuickslotEntry *> *container;
                    std::MapNode *node;
                } end;
                end.container = bar;
                end.node = end.container->head;
                if (owner == 0 || owner != end.container)
                {
                    _invalid_parameter_noinfo();
                    end.container = bar;
                }
                std::map<int, QuickslotEntry *> *fallback = end.container;

                if (node != end.node)
                {
                    if (owner == 0)
                        _invalid_parameter_noinfo();
                    if (node == owner->head)
                        _invalid_parameter_noinfo();
                    node = (std::MapNode *)((char *)node + 0x10);
                }
                else
                {
                    node = (std::MapNode *)((char *)fallback + 0x10);
                }
                QuickslotEntry *e = *(QuickslotEntry **)node;
                if (e != 0 && e->unk0 != 0)
                {
                    value = FindInstance(e->unk0, (ECBase::ECString *)&e->name);
                    if (value == 0)
                    {
                        if (e->resRef.IsNotEmpty())
                        {
                            value = ((AbilityChains *)this)
                                        ->CreateAbilityInstance(e->unk0, 0, (ECBase::ECString *)&e->name, &e->resRef);
                        }
                    }
                }
                slots->at(idx).Set(value);
                off += 0x10;
                idx = idx + 1;
            } while (idx < slots->size());
        }
        quickslotsDirty = false;
    }
}
