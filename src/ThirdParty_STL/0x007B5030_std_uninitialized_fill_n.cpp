#include <vector>
namespace GUI { namespace HeadPreset { struct MaterialValue { int d[16]; bool operator==(const MaterialValue& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialValue& o) const { return d[0] < o.d[0]; } }; } }
// FUNCTION: 0x007B5030 std::vector<GUI::HeadPreset::MaterialValue>::_Ufill
template class std::vector<GUI::HeadPreset::MaterialValue>;
