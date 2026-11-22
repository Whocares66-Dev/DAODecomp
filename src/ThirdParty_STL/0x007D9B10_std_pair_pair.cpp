#include "StringHandlePair.h"
#include <utility>

namespace EC { namespace Cutscene { namespace Actor {
class FollowerAniHackEntry {
public:
    FollowerAniHackEntry(const FollowerAniHackEntry& source);
    std::wstring name;
    int list0[4];
    int list1[4];
};
} } }

typedef EC::Cutscene::Actor::FollowerAniHackEntry Entry;

// FUNCTION: 0x007D9B10 std::pair<std::wstring const,EC::Cutscene::Actor::FollowerAniHackEntry>::pair
template std::pair<const std::wstring, Entry>::pair(const std::wstring&, const Entry&);
