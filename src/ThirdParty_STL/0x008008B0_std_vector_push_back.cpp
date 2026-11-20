#include <vector>
namespace GUI { namespace HeadPreset {
struct MaterialVector { MaterialVector(); MaterialVector(const MaterialVector&); ~MaterialVector(); int data[19]; };
} }
// FUNCTION: 0x008008B0 std::vector<GUI::HeadPreset::MaterialVector>::push_back
template class std::vector<GUI::HeadPreset::MaterialVector>;
