// Candidate for 0x007D7CE0 EC::Cutscene::Actor::FollowerAniHackEntry::FollowerAniHackEntry.

namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
};
template <class T>
struct vector {
    vector(unsigned int count);
    ~vector();
    int pad0, pad1, pad2, pad3;
};
}

namespace EC {
namespace Cutscene {
namespace Actor {
class FollowerAniHackEntry {
public:
    FollowerAniHackEntry();
    std::wstring name;                   // +0x00 (0x1C)
    std::vector<std::wstring> list0;     // +0x1C
    std::vector<std::wstring> list1;     // +0x2C
};
}
}
}

using namespace EC::Cutscene::Actor;

// FUNCTION: 0x007D7CE0
FollowerAniHackEntry::FollowerAniHackEntry() : list0(0), list1(0) {
}
