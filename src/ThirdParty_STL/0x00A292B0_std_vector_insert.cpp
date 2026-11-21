#include <vector>
namespace EC { struct ModelPlacement { struct LightmapAtlas { int d[18]; bool operator==(const LightmapAtlas& o) const { return d[0] == o.d[0]; } bool operator<(const LightmapAtlas& o) const { return d[0] < o.d[0]; } }; }; }
// FUNCTION: 0x00A292B0 std::vector<EC::ModelPlacement::LightmapAtlas>::insert
template class std::vector<EC::ModelPlacement::LightmapAtlas>;
