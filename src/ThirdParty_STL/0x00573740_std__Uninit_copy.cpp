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

struct MeshLightmapRecord {
    ~MeshLightmapRecord();
    std::wstring a1;
    int pad[4];
    std::wstring b;
    
};
// FUNCTION: 0x00573740 std::_Uninit_copy<MeshLightmapRecord *>
void* g_0_0 = (void*)(MeshLightmapRecord*(*)(MeshLightmapRecord*,MeshLightmapRecord*,MeshLightmapRecord*,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<MeshLightmapRecord*,MeshLightmapRecord*>;


