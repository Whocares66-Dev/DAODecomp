#include <algorithm>
#include "Quaternion.h"  // verified class header (tools/adopt.py)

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
