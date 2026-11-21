#include <algorithm>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace std { struct wstring { int pad[7]; wstring& operator=(const wstring&); }; }
namespace Math {  }
struct MeshLightmapRecord {
    std::wstring first;
    Math::VectorUA4f vector;
    std::wstring second;
    __forceinline MeshLightmapRecord& operator=(const MeshLightmapRecord& o) {
        first = o.first;
        vector.Math::VectorUA4f::VectorUA4f(&o.vector);
        second = o.second;
        return *this;
    }
};
// FUNCTION: 0x005732B0 std::_Fill<MeshLightmapRecord *>
template void std::_Fill(MeshLightmapRecord*, MeshLightmapRecord*, const MeshLightmapRecord&);
