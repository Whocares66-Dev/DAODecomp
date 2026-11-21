#include <vector>
namespace GUI { class HeadPreset { public: struct MaterialVector { int d[19]; bool operator==(const MaterialVector& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialVector& o) const { return d[0] < o.d[0]; } }; }; }
// FUNCTION: 0x007B5070 std::vector<GUI::HeadPreset::MaterialVector>::_Ufill
template class std::vector<GUI::HeadPreset::MaterialVector>;
