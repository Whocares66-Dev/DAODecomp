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
// FUNCTION: 0x00572BF0 std::_Copy_backward_opt<MeshLightmapRecord *>
template MeshLightmapRecord* std::_Copy_backward_opt(MeshLightmapRecord*, MeshLightmapRecord*, MeshLightmapRecord*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
