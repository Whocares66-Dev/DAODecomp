#include "StringHandlePair.h"
#include <utility>
#include <new>

namespace EC {
namespace Cutscene {
namespace Actor {
class FollowerAniHackEntry {
public:
    FollowerAniHackEntry(const FollowerAniHackEntry& source);
    std::wstring name;
    int lists[8];
};
}
}
}

typedef std::pair<const std::wstring, EC::Cutscene::Actor::FollowerAniHackEntry> FollowerPair;

#pragma inline_depth(0)
// FUNCTION: 0x007D7740 std::pair::pair
void CopyFollowerPair(FollowerPair* dest, const FollowerPair& source)
{
    new (dest) FollowerPair(source);
}
