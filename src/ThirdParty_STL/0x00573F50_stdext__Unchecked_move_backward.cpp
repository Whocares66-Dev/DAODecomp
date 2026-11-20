// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
#include <algorithm>
struct MeshLightmapRecord { int d[18]; MeshLightmapRecord& operator=(const MeshLightmapRecord& o) { for (int i=0;i<18;++i) d[i]=o.d[i]; return *this; } };
// Forwards the iterator range to the STL backward-copy dispatcher.
// FUNCTION: 0x00573F50 std::_Move_backward<MeshLightmapRecord*>
void* g_0_0 = (void*)(MeshLightmapRecord*(*)(MeshLightmapRecord*,MeshLightmapRecord*,MeshLightmapRecord*))&std::_Move_backward<MeshLightmapRecord*,MeshLightmapRecord*>;
