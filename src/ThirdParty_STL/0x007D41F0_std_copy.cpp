#include <vector>
namespace EC { namespace Cutscene { namespace Actor { struct BlendGadRecord { int d[9]; bool operator==(const BlendGadRecord& o) const { return d[0] == o.d[0]; } bool operator<(const BlendGadRecord& o) const { return d[0] < o.d[0]; } }; } } }
// FUNCTION: 0x007D41F0 std::vector<EC::Cutscene::Actor::BlendGadRecord>::_Ucopy
template class std::vector<EC::Cutscene::Actor::BlendGadRecord>;
