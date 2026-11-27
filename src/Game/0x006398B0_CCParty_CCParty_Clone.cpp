#include "ECBase/ECHashMap.h"
#include "FollowerInfo.h"
#include "Map.h"
#include "PartyStoredItem.h"

typedef stdext::hash_map<unsigned int, FollowerInfo, ECBase::ECHashParams<unsigned int> > FollowerMap;
template<> __declspec(noinline) FollowerMap::hash_map(const FollowerMap::key_compare& c, const FollowerMap::allocator_type& a) : _Mybase(c, a) {}
template<> inline ECBase::ECHashMap<unsigned int, FollowerInfo>::ECHashMap(const unsigned int& key, const FollowerInfo& value)
    : Base(FollowerMap::key_compare(), FollowerMap::allocator_type()), defaultKey(key), defaultValue(value) {}
template<> __forceinline Map<unsigned int, PartyStoredItem>::Map() {
    defaultValue.unk0 = 0;
    defaultValue.slot = 0;
    ((unsigned int*)&entries)[2] = 0;
    defaultValue.unk8 = 0;
}

#include "CCParty.h"
#include "SmartData/ObjectIDMemberLookup.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"

extern unsigned char DAT_00B59405;

// FUNCTION: 0x006398B0
CCParty::CCParty(const CCParty&)
    : CGameObject(DAT_00B59405, 0xffffffff),
      partyPickerGuiStatus(0), autoLevelDefault(false), quickbarLocked(false), holdPositions(false), quickbarExpandValue(0.0f),
      members(ECBase::ECDynArray<unsigned int>(0)),
      memberSelected(ECBase::ECDynArray<SmartData::Attribute<bool> >(0)),
      summons(ECBase::ECDynArray<unsigned int>(0)),
      summonSelected(ECBase::ECDynArray<SmartData::Attribute<bool> >(0)),
      unk138(ECBase::ECDynArray<unsigned int>(0)),
      selectableMemberCount(0), selectedCount(0), selectedChar(0), selectedIds(0),
      selectedCreatures(ECBase::ECDynArray<CCCreature*>(0)),
      maxMembers(0), survivalSkill(0), capturedOnDeath(false),
      leader(0), hero(0), memberRecords(0), activePartyIds(0),
      poolMembers(ECBase::ECDynArray<unsigned int>(0)),
      nonPartyFollowerIds(0),
      partyPickerList(ECBase::ECDynArray<PartyPickerEntry*>(0)),
      trackedCreatures(ECBase::ECDynArray<unsigned int>(0)),
      inCamp(false), seenLines(0),
      approval(ECBase::ECDynArray<PartyMemberApproval*>(0)),
      unk320(0.0f), unk324(0.0f), unk328(0.0f),
      survivalSet(0)
{
}
