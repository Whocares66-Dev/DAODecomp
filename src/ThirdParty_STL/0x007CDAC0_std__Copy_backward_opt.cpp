#include <algorithm>
class Quaternion {
public:
    float x, y, z, w;
    Quaternion& operator=(const Quaternion& o) { x=o.x; y=o.y; z=o.z; w=o.w; return *this; }
};
namespace EC { namespace Cutscene { namespace Actor {
struct BlendGadRecord {
    float time;
    float position[3];
    Quaternion orientation;
    bool flag;
};
}}}
// FUNCTION: 0x007CDAC0 std::_Copy_backward_opt<EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord*>
template EC::Cutscene::Actor::BlendGadRecord* __cdecl std::_Copy_backward_opt<EC::Cutscene::Actor::BlendGadRecord*, EC::Cutscene::Actor::BlendGadRecord*>(EC::Cutscene::Actor::BlendGadRecord*, EC::Cutscene::Actor::BlendGadRecord*, EC::Cutscene::Actor::BlendGadRecord*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
