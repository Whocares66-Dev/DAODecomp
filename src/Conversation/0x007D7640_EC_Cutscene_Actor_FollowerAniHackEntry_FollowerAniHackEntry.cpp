#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace std {

}

namespace ECBase {

template <class T>
struct ECDynArray {
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
    int pad0, pad1, pad2, pad3;
};
}

namespace EC {
namespace Cutscene {
namespace Actor {
class FollowerAniHackEntry {
public:
    FollowerAniHackEntry(const FollowerAniHackEntry& src);
    ECBase::ECString name;                             // +0x00 (0x1C)
    ECBase::ECDynArray<ECBase::ECString> list0;    // +0x1C
    ECBase::ECDynArray<ECBase::ECString> list1;    // +0x2C
};
}
}
}

using namespace EC::Cutscene::Actor;

// FUNCTION: 0x007D7640
FollowerAniHackEntry::FollowerAniHackEntry(const FollowerAniHackEntry& src) : name(src.name), list0(src.list0), list1(src.list1) {
}
