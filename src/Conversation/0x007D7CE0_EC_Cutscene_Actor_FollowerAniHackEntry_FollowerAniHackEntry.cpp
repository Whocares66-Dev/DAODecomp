#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <vector>
// Candidate for 0x007D7CE0 EC::Cutscene::Actor::FollowerAniHackEntry::FollowerAniHackEntry.



namespace EC {
namespace Cutscene {
namespace Actor {
class FollowerAniHackEntry {
public:
    FollowerAniHackEntry();
    ECBase::ECString name;                   // +0x00 (0x1C)
    ECBase::ECDynArray<ECBase::ECString> list0;     // +0x1C
    ECBase::ECDynArray<ECBase::ECString> list1;     // +0x2C
};
}
}
}

using namespace EC::Cutscene::Actor;

// FUNCTION: 0x007D7CE0
FollowerAniHackEntry::FollowerAniHackEntry() : list0(0), list1(0) {
}
