#include <vector>
struct MeshLightmapRecord { std::vector<int> v; int d[13]; ~MeshLightmapRecord() {} };
// FUNCTION: 0x00575740 std::vector<MeshLightmapRecord>::~vector
template class std::vector<MeshLightmapRecord>;
