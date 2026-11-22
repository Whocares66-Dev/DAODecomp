// Keep the compiler's wstring typedef distinct from the header's ABI declaration.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#define vector ModelPlacementHeaderVector
#include "EC/ModelPlacement.h"
#undef vector
// FUNCTION: 0x00A29360 std::vector<EC::ModelPlacement::LightmapAtlas>::push_back
template void std::vector<EC::ModelPlacement::LightmapAtlas>::push_back(const EC::ModelPlacement::LightmapAtlas&);
