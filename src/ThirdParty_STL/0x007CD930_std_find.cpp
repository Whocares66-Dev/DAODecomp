#include <algorithm>
namespace ECBase {
class ECString {
public:
    char data[0x1c];
    bool operator==(const ECString& other);
};
}
namespace EC { namespace Cutscene { namespace Actor {
struct ClipRecord {
    ECBase::ECString a, b;
    float c, d;
    int e;
    bool operator==(const ClipRecord& other) const {
        return const_cast<ECBase::ECString&>(a) == other.a && const_cast<ECBase::ECString&>(b) == other.b && c == other.c && d == other.d && e == other.e;
    }
};
}}}
// FUNCTION: 0x007CD930 std::_Find
EC::Cutscene::Actor::ClipRecord* (*force_find)(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, const EC::Cutscene::Actor::ClipRecord&) = &std::find<EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord>;
