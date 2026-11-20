#include <algorithm>

namespace std {
class wstring {
public:
    wstring& operator=(const wstring&);
    int pad[7];
};
}

namespace EC { namespace Cutscene { namespace Actor {
class ClipRecord {
public:
    std::wstring name;
    std::wstring desc;
    float f38;
    float f3c;
    int i40;
};
}}}

// FUNCTION: 0x007CD9A0 std::_Copy_opt<EC::Cutscene::Actor::ClipRecord*,EC::Cutscene::Actor::ClipRecord*>
template EC::Cutscene::Actor::ClipRecord* std::_Copy_opt<EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*>(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
