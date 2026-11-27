#include "SmartData/Attribute.h"
#include "CGameObject.h"
#include "EffectMatcherVector.h"
#include "EffectsHolder.h" // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
namespace EffectPredicates {
class EffectMatcher {
public:
  static bool __stdcall IdIs(CGameEffect *, int);
};
} // namespace EffectPredicates
namespace std {
template <> class vector<EffectMatcher> {
public:
  void clear(bool release);
};
} // namespace std
extern "C" void __cdecl _invalid_parameter_noinfo();
__forceinline void PushBackMatcher(EffectMatcherVector &matchers,
                                   bool(__stdcall *fn)(CGameEffect *, int),
                                   unsigned id, bool flag) {
  EffectMatcher m;
  m.fn = (void *)fn;
  m.arg = id;
  m.flag = flag;
  matchers.PushBack(&m);
}
class CCObject : public CGameObject {
public:
  char pad18[0x70 - 0x18];
  EffectsHolder effects;
  char pad78[0x440 - 0x78];
};
typedef SmartData::Attribute<int, SmartData::NoMemberLookup,
                             SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    IntAttribute;
namespace SmartData {
template <>
class Attribute<ECBase::ECDynArray<IntAttribute>, NoMemberLookup,
                InternalStorage, ObserverNotification> {
public:
  int unk0[3];
  ECBase::ECDynArray<IntAttribute> value;
  __declspec(noinline) ECBase::ECDynArray<IntAttribute> &Get() { return value; }
};
} // namespace SmartData
class CCItem : public CCObject {
public:
  char pad440[0x680 - 0x440];
  SmartData::Attribute<ECBase::ECDynArray<IntAttribute>,
                       SmartData::NoMemberLookup, SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      properties;
  char pad69C[0x6b8 - 0x69c];
  ECBase::ECDynArray<int> propertyEffectIds;
  ECBase::ECDynArray<int> propertyVfxIds;
  int currentVfxPropertyId;
  unsigned currentVfxPower;
  void RemovePropertyEffects(CCObject *creature, unsigned index);
};
// FUNCTION: 0x00757CF0
void CCItem::RemovePropertyEffects(CCObject *creature, unsigned index) {
  EffectMatcherVector matchers(0);
  PushBackMatcher(matchers, &EffectPredicates::EffectMatcher::IdIs,
                  propertyEffectIds[index], false);
  creature->effects.RemoveMatchingEffects(&matchers, true);
  propertyEffectIds[index] = -1;
  ((std::vector<EffectMatcher> *)&matchers)->clear(false);
  PushBackMatcher(matchers, &EffectPredicates::EffectMatcher::IdIs,
                  propertyVfxIds[index], false);
  effects.immediate = true;
  effects.RemoveMatchingEffects(&matchers, true);
  effects.immediate = false;
  propertyVfxIds[index] = -1;
  if (properties.Get()[index].Get() == currentVfxPropertyId) {
    currentVfxPropertyId = 200000;
    currentVfxPower = 0;
  }
  vf64();
}
