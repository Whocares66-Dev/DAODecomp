#pragma once
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <stddef.h>
#include "Ability.h"

class Ability;
class CooldownEntry;
class ResRef;
namespace ECBase
{
template <class T> class ECDynArray;
}

// An ability a creature owns (spell, talent, skill or item ability):
// SmartObject-derived, its attributes registered by name in the constructor
// (structs.csv AbilityInstance).
class AbilityInstance : public SmartData::SmartObject
{
  public:
    AbilityInstance();                           // 0x0075A230
    virtual ~AbilityInstance();                  // slot 4, 0x0075A880 (body 0x0075A0E0)
    void ResetAttributes();                      // 0x00759FA0
    void SetCooldownEntry(CooldownEntry *entry); // 0x0075A8A0
    void ReadItemDisplay(AbilityInstance *instance,
                         const ResRef *itemTemplate); // 0x0062A1B0
    AbilityInstance *FindInList(int abilityId, ECBase::ECDynArray<AbilityInstance *> *instanceList,
                                ECBase::ECString *itemTag);                          // 0x0062A300
    SmartData::Attribute<Ability *, SmartData::PointerMemberLookup> abilityTemplate; // +0x58
    SmartData::Attribute<unsigned int> status;                                       // +0x68
    SmartData::Attribute<int> isError;                                               // +0x78
    SmartData::Attribute<unsigned int> error;                                        // +0x88
    SmartData::Attribute<int> isWarning;                                             // +0x98
    SmartData::Attribute<unsigned int> warning;                                      // +0xA8
    SmartData::Attribute<unsigned int, ObjectIDMemberLookup> sourceItem;             // +0xB8
    SmartData::Attribute<ECBase::ECString> sourceItemTag;                            // +0xC8
    SmartData::Attribute<ECBase::ECString> sourceItemName;                           // +0xF0
    SmartData::Attribute<ECBase::ECString> refTemplate;                              // +0x118
    SmartData::Attribute<ECBase::ECString> itemIcon;                                 // +0x140
    SmartData::Attribute<int> pendingActivation;                                     // +0x168
    CooldownEntry *cooldownEntry;                                                    // +0x178
};

typedef char AbilityInstance_abilityTemplate_at_0x58[offsetof(AbilityInstance, abilityTemplate) == 0x58 ? 1 : -1];
typedef char AbilityInstance_sourceItemTag_at_0xC8[offsetof(AbilityInstance, sourceItemTag) == 0xC8 ? 1 : -1];
typedef char AbilityInstance_itemIcon_at_0x140[offsetof(AbilityInstance, itemIcon) == 0x140 ? 1 : -1];
typedef char AbilityInstance_cooldownEntry_at_0x178[offsetof(AbilityInstance, cooldownEntry) == 0x178 ? 1 : -1];
typedef char AbilityInstance_size_0x17C[sizeof(AbilityInstance) == 0x17C ? 1 : -1];

namespace SmartData
{
template <>
ECBase::ECString *Attribute<AbilityInstance *, PointerMemberLookup, InternalStorage, ObserverNotification>::GetTextInto(ECBase::ECString *);
} // namespace SmartData
