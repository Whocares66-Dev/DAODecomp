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

namespace EC { namespace Cutscene { namespace Actor { struct BlendGadRecord { int d[9];  BlendGadRecord& operator=(const BlendGadRecord& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4]; d[5] = o.d[5]; d[6] = o.d[6]; d[7] = o.d[7]; d[8] = o.d[8]; return *this; } bool operator==(const BlendGadRecord& o) const { return d[0] == o.d[0]; } bool operator<(const BlendGadRecord& o) const { return d[0] < o.d[0]; } };  } } }
// FUNCTION: 0x007CFFF0 std::copy<EC::Cutscene::Actor::BlendGadRecord*>
void* g_0_0 = (void*)(EC::Cutscene::Actor::BlendGadRecord*(*)(EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord*))&std::copy<EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord* >;
void* g_0_1 = (void*)(EC::Cutscene::Actor::BlendGadRecord*(*)(EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord*))&stdext::unchecked_copy<EC::Cutscene::Actor::BlendGadRecord*,EC::Cutscene::Actor::BlendGadRecord* >;
