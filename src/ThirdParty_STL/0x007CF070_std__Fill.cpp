#include <algorithm>
class Quaternion {
public:
 float x,y,z,w;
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
// FUNCTION: 0x007CF070 std::_Fill<EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord>
template void std::_Fill(EC::Cutscene::Actor::BlendGadRecord*, EC::Cutscene::Actor::BlendGadRecord*, const EC::Cutscene::Actor::BlendGadRecord&);
