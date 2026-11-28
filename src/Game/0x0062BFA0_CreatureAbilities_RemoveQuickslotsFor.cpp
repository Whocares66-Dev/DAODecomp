#include <xtree>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "QuickslotEntry.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"
namespace std
{
template <class K, class V, class Compare, class Alloc, bool Multi> class _Tmap_traits : public _Container_base
{
  public:
    typedef K key_type;
    typedef pair<const K, V> value_type;
    typedef Compare key_compare;
    class value_compare;
    typedef Alloc allocator_type;
    typedef value_type *_ITptr;
    typedef value_type &_IReft;
    enum
    {
        _Multi = Multi
    };
    Compare comp;
};
template <class K, class V> class map : public _Tree<_Tmap_traits<K, V, less<K>, allocator<pair<const K, V> >, false> >
{
};
} // namespace std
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
template <class T, class A, class B, class C> struct Attribute
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void Set(T);
    int pad[3];
};
} // namespace SmartData
typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    AbilityAttr;
#include "Stub.h"

template <class K, class V> class Map
{
  public:
    std::map<K, V> map;
    K defaultKey;
    V defaultValue;
    struct Iterator
    {
        typename std::map<K, V>::iterator it;
        bool valid;
    };
    __forceinline const V &Value(const Iterator &cursor) const
    {
        if (cursor.valid)
            return cursor.it->second;
        return defaultValue;
    }
    __forceinline const K &Key(const Iterator &cursor) const
    {
        if (cursor.valid)
            return cursor.it->first;
        return defaultKey;
    }
    void Release(Iterator &);
};
template <class K, class V> void Map<K, V>::Release(Iterator &c)
{
    if (c.valid)
    {
        delete c.it->second;
        map.erase(c.it);
        c.valid = false;
    }
}
class CreatureAbilities
{
  public:
    int pad0[4];
    SmartData::Attribute<ECBase::ECDynArray<AbilityAttr>, SmartData::IndexedMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        quickSlots;
    int pad1[(0x14c - 0x20) / 4];
    Map<int, QuickslotEntry *> quickbars[5];
    int activeQuickbar;
    void RemoveQuickslotsFor(int, ECBase::ECString *);
};
// FUNCTION: 0x0062BFA0
void CreatureAbilities::RemoveQuickslotsFor(int abilityId, ECBase::ECString *itemTag)
{
    Map<int, QuickslotEntry *> &bar = quickbars[activeQuickbar];
    Map<int, QuickslotEntry *>::Iterator cursor;
    ECBase::ECDynArray<AbilityAttr> *table = (ECBase::ECDynArray<AbilityAttr> *)((Stub *)&quickSlots)->GetAddress_0xC();
    if (!bar.map.empty())
    {
        cursor.it = bar.map.begin();
        cursor.valid = true;
        do
        {
            QuickslotEntry *entry = bar.Value(cursor);
            if (entry && entry->unk0 == abilityId && (!itemTag || *itemTag == (ECBase::ECString &)entry->name))
            {
                (*table)[bar.Key(cursor)].Set(0);
                bar.Release(cursor);
                if (bar.map.empty())
                    return;
                cursor.it = bar.map.begin();
                cursor.valid = true;
            }
            else
            {
                if (!cursor.valid)
                    return;
                ++cursor.it;
                if (cursor.it == bar.map.end())
                    return;
            }
        } while (cursor.valid);
    }
}
