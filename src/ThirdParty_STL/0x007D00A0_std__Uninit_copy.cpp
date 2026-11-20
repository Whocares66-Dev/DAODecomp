#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

namespace EC { namespace Cutscene { namespace Actor {
struct ClipRecord {
    std::wstring text;
    int data[10];
    ClipRecord();
    ClipRecord(const ClipRecord&);
    ~ClipRecord();
};
}}}
// FUNCTION: 0x007D00A0 std::_Uninit_copy<EC::Cutscene::Actor::ClipRecord*>
template EC::Cutscene::Actor::ClipRecord* std::_Uninit_copy(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, std::allocator<EC::Cutscene::Actor::ClipRecord>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);


