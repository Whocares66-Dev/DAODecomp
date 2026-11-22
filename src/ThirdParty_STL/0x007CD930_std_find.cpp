// Keep the verified header's string class separate from VC8's wstring alias.
#define wstring VC8WString
#include <algorithm>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef wstring
#include "EC/Cutscene/Actor/ClipRecord.h"  // verified class header (tools/adopt.py)
namespace EC { namespace Cutscene { namespace Actor {
inline bool operator==(const ClipRecord& record, const ClipRecord& other) {
    return reinterpret_cast<ECBase::ECString&>(const_cast<std::wstring&>(record.name)) == reinterpret_cast<const ECBase::ECString&>(other.name)
        && reinterpret_cast<ECBase::ECString&>(const_cast<std::wstring&>(record.desc)) == reinterpret_cast<const ECBase::ECString&>(other.desc)
        && record.f38 == other.f38 && record.f3c == other.f3c && record.i40 == other.i40;
}
}}}
// FUNCTION: 0x007CD930 std::_Find
EC::Cutscene::Actor::ClipRecord* (*force_find)(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, const EC::Cutscene::Actor::ClipRecord&) = &std::find<EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord>;
