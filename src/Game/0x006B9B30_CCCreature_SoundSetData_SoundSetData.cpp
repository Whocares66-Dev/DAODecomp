#include "Resources.h"
#include <hash_map>
#include "ECBase/ECHashParams.h"

// The map's traits are ECBase::ECHashParams: its key_compare and allocator
// temporaries take no frame slot of their own (both are addressed at the
// parameter, 0x006B9B58/0x006B9B5D), which hash_compare<ECString,
// less<ECString> > does not give. The default hash_map() is inline; the call at
// 0x006B9B6C is its base's out-of-line constructor _Hash(const key_compare&,
// const allocator_type&) 0x006B0FB0 (the library's
// stdext::hash_map<std::wstring,Resources>::hash_map).
typedef ECBase::ECHashParams<ECBase::ECString> SoundSetCompare;
typedef stdext::hash_map<ECBase::ECString, Resources, SoundSetCompare> SoundSetMap;

namespace CCCreature
{
class SoundSetData
{
  public:
    SoundSetData(Resources unused);
    SoundSetMap map;
    ECBase::ECString name;
    Resources res;
};
} // namespace CCCreature

// FUNCTION: 0x006B9B30
CCCreature::SoundSetData::SoundSetData(Resources unused) : map(), name(), res(unused)
{
}
