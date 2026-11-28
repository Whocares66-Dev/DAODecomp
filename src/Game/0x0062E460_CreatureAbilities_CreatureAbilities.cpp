#include "SmartData/ObserverNotification.h"
class AbilityInstance;
class AbilityGUIInfo;
class QuickslotEntry;
#include "Stub.h"
namespace SmartData
{
struct NoMemberLookup
{
};
struct IndexedMemberLookup
{
};
struct IndexedPointerMemberLookup
{
};
struct PointerMemberLookup
{
};
struct InternalStorage
{
};
template <class T, class L = NoMemberLookup, class S = InternalStorage, class N = ObserverNotification> class Attribute
{
  public:
    Attribute(const T &);
    ~Attribute();
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    char pad[sizeof(T) == 1 || sizeof(T) == 4 ? 12 : 24];
};
} // namespace SmartData
namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int a, b, c, d;
    ECDynArray(unsigned);
    __forceinline ~ECDynArray();
    void Resize(unsigned);
};
} // namespace ECBase
namespace std
{
template <class T> class vector
{
  public:
    int a, b, c, d;
    vector(unsigned);
    void _Tidy();
    ~vector();
};
class wstring
{
    char pad[28];

  public:
    wstring();
    ~wstring();
};
template <class K, class V> class map
{
    char pad[20];

  public:
    map();
    ~map();
};
} // namespace std
template <class T> ECBase::ECDynArray<T>::~ECDynArray()
{
    ((std::vector<void *> *)this)->_Tidy();
}
typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> AbilityAttribute;
template <> __forceinline ECBase::ECDynArray<AbilityAttribute>::~ECDynArray()
{
    ((std::vector<AbilityAttribute> *)this)->_Tidy();
}
typedef ECBase::ECDynArray<AbilityAttribute> Slots;
typedef ECBase::ECDynArray<AbilityInstance *> Abilities;
typedef ECBase::ECDynArray<AbilityGUIInfo *> Chains;
class CreatureAbilities
{
  public:
    SmartData::Attribute<bool> quickbarLocked;
    SmartData::Attribute<Slots, SmartData::IndexedMemberLookup> quickSlots;
    bool quickslotsDirty;
    char pad2d[3];
    SmartData::Attribute<int> autoLevelUp;
    SmartData::Attribute<Abilities, SmartData::IndexedPointerMemberLookup> spells, talents, skills, itemAbilities;
    SmartData::Attribute<Chains, SmartData::IndexedPointerMemberLookup> talentChains, spellChains, skillChains;
    std::wstring moduleList, moduleOverrideList;
    ECBase::ECDynArray<unsigned long long> lastQueuedAbilities;
    std::map<int, QuickslotEntry *> quickbars[5];
    int activeQuickbar;
    CreatureAbilities();
};
// FUNCTION: 0x0062E460
CreatureAbilities::CreatureAbilities()
    : quickbarLocked(false), quickSlots(Slots(0)), quickslotsDirty(true), autoLevelUp(0), spells(Abilities(0)),
      talents(Abilities(0)), skills(Abilities(0)), itemAbilities(Abilities(0)), talentChains(Chains(0)),
      spellChains(Chains(0)), skillChains(Chains(0)), lastQueuedAbilities(0), activeQuickbar(0)
{
    ((Slots *)((Stub *)&quickSlots)->GetAddress_0xC())->Resize(0x32);
    quickSlots.vf9();
}
