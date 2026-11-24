#include "Resources.h"
#include <hash_map>

// The exe keeps the base _Hash constructor out of line for this instantiation (0x006B0FB0); hash_map() is inline.
typedef stdext::_Hmap_traits<ECBase::ECString, Resources, stdext::hash_compare<ECBase::ECString, std::less<ECBase::ECString> >,
    std::allocator<std::pair<const ECBase::ECString, Resources> >, false> SoundSetTraits;
template<> stdext::_Hash<SoundSetTraits>::_Hash(const stdext::_Hash<SoundSetTraits>::key_compare& traits,
    const stdext::_Hash<SoundSetTraits>::allocator_type& al);

namespace CCCreature {
class SoundSetData {
public:
    SoundSetData(Resources unused);
    stdext::hash_map<ECBase::ECString, Resources> map;
    ECBase::ECString name;
    Resources res;
};
}

// FUNCTION: 0x006B9B30
CCCreature::SoundSetData::SoundSetData(Resources unused)
    : map(), name(), res(unused)
{}
