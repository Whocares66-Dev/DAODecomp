// Candidate for 0x0062D380 CreatureAbilities::~CreatureAbilities.

#include "Stub.h"
#include "SmartData/ObserverNotification.h"

struct unk_ptr;
struct AbilityInstance;
struct AbilityGUIInfo;
struct QuickslotEntry;

namespace ECBase {
template <class E> struct ECDynArray {
  void DestroyAll(char freeStorage);
};
} // namespace ECBase

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};

struct IndexedPointerMemberLookup {};
struct IndexedMemberLookup {};
struct PointerMemberLookup {};

template <class T> struct AttrSize {
  enum { value = 0x1C };
};
template <> struct AttrSize<int> {
  enum { value = 0x10 };
};
template <> struct AttrSize<bool> {
  enum { value = 0x10 };
};

template <class T, class L, class S, class N> struct Attribute {
  char pad[AttrSize<T>::value];
  ~Attribute();
};
} // namespace SmartData

namespace std {
struct wstring {
  int pad[7];
  ~wstring();
};

template <class T> struct vector {
  int pad[4];
  void _Tidy() throw();
  ~vector() { _Tidy(); }
};

template <class K, class V> struct map {
  int pad[5];
  void _Tidy() throw();
  ~map() { _Tidy(); }
};
} // namespace std

typedef SmartData::Attribute<
    ECBase::ECDynArray<unk_ptr>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>
    DynAttrDummy;

class CreatureAbilities {
public:
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      quickbarLocked;
  SmartData::Attribute<
      ECBase::ECDynArray<SmartData::Attribute<
          AbilityInstance *, SmartData::PointerMemberLookup,
          SmartData::InternalStorage, SmartData::ObserverNotification> >,
      SmartData::IndexedMemberLookup, SmartData::InternalStorage,
      SmartData::ObserverNotification>
      quickSlots;
  bool quickslotsDirty;
  char pad0[3];
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      autoLevelUp;
  SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
                       SmartData::IndexedPointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      spells;
  SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
                       SmartData::IndexedPointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      talents;
  SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
                       SmartData::IndexedPointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      skills;
  SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
                       SmartData::IndexedPointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      itemAbilities;
  SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,
                       SmartData::IndexedPointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      talentChains;
  SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,
                       SmartData::IndexedPointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      spellChains;
  SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,
                       SmartData::IndexedPointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      skillChains;
  std::wstring moduleList;
  std::wstring moduleOverrideList;
  std::vector<void *> lastQueuedAbilities;
  std::map<int, QuickslotEntry *> quickbars[5];
  int activeQuickbar;
  template <class K, class V> void DeleteAndClearMap();
  ~CreatureAbilities();
};

// FUNCTION: 0x0062D380
CreatureAbilities::~CreatureAbilities() {
  ((ECBase::ECDynArray<unk_ptr> *)((Stub *)&this->spells)->GetAddress_0xC())
      ->DestroyAll(0);
  ((ECBase::ECDynArray<unk_ptr> *)((Stub *)&this->talents)->GetAddress_0xC())
      ->DestroyAll(0);
  ((ECBase::ECDynArray<unk_ptr> *)((Stub *)&this->skills)->GetAddress_0xC())
      ->DestroyAll(0);
  ((ECBase::ECDynArray<unk_ptr> *)((Stub *)&this->talentChains)
       ->GetAddress_0xC())
      ->DestroyAll(0);
  ((ECBase::ECDynArray<unk_ptr> *)((Stub *)&this->spellChains)
       ->GetAddress_0xC())
      ->DestroyAll(0);
  ((ECBase::ECDynArray<unk_ptr> *)((Stub *)&this->skillChains)
       ->GetAddress_0xC())
      ->DestroyAll(0);
  ((ECBase::ECDynArray<unk_ptr> *)((Stub *)&this->itemAbilities)
       ->GetAddress_0xC())
      ->DestroyAll(0);
  std::map<int, QuickslotEntry *> *q = quickbars;
  int n = 5;
  do {
    ((CreatureAbilities *)q)->DeleteAndClearMap<int, QuickslotEntry *>();
    q = (std::map<int, QuickslotEntry *> *)((char *)q + 0x14);
  } while (--n != 0);
}
