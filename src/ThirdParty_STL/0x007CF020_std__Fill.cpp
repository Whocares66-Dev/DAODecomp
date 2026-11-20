#include <algorithm>

namespace std {
class wstring {
public:
    int pad0[7];
    wstring& operator=(const wstring& other);
};
}

namespace EC {
namespace Cutscene {
namespace Actor {
struct ClipRecord {
    std::wstring name;
    std::wstring path;
    float weightA;
    float weightB;
    int flags;
};
}
}
}

using EC::Cutscene::Actor::ClipRecord;

// FUNCTION: 0x007CF020 std::_Fill<EC.Cutscene.Actor.ClipRecord*,EC.Cutscene.Actor.ClipRecord>
template void std::_Fill(ClipRecord*, ClipRecord*, const ClipRecord&);
