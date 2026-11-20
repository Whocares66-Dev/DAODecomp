#include <algorithm>
#include <iterator>
namespace EC { namespace Cutscene { class Actor { public:
struct BlendGadRecord {
 float f0, f1, f2, f3;
 struct Group { float a,b,c,d; unsigned char g; Group& operator=(const Group& o) { a=o.a; b=o.b; c=o.c; d=o.d; g=o.g; return *this; } } group;
};
}; } }
// FUNCTION: 0x007CD9F0 std::_Copy_opt<EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord*>
template EC::Cutscene::Actor::BlendGadRecord* std::_Copy_opt(EC::Cutscene::Actor::BlendGadRecord*, EC::Cutscene::Actor::BlendGadRecord*, EC::Cutscene::Actor::BlendGadRecord*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

