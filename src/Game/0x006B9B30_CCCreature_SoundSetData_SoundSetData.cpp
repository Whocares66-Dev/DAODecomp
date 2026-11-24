#include "Resources.h"
#include <hash_map>

// The exe keeps this instantiation's hash_map(const key_compare&, const allocator_type&) out of line (0x006B0FB0, the
// library's stdext::hash_map<std::wstring,Resources>::hash_map); the constructor below passes it the two temporaries.
typedef stdext::hash_compare<ECBase::ECString, std::less<ECBase::ECString> > SoundSetCompare;
typedef stdext::hash_map<ECBase::ECString, Resources, SoundSetCompare> SoundSetMap;
template<> SoundSetMap::hash_map(const SoundSetMap::key_compare& traits, const SoundSetMap::allocator_type& al);

namespace CCCreature {
class SoundSetData {
public:
    SoundSetData(Resources unused);
    SoundSetMap map;
    ECBase::ECString name;
    Resources res;
};
}

// FUNCTION: 0x006B9B30
CCCreature::SoundSetData::SoundSetData(Resources unused)
    : map(SoundSetCompare(), SoundSetMap::allocator_type()), name(), res(unused)
{}
