#include <vector>
namespace GUI { namespace HeadPreset {
struct Texture { int data[21]; Texture(); Texture(const Texture&); ~Texture(); Texture& operator=(const Texture&); };
} }
// FUNCTION: 0x00800950 std::vector<GUI::HeadPreset::Texture>::push_back
template class std::vector<GUI::HeadPreset::Texture>;
