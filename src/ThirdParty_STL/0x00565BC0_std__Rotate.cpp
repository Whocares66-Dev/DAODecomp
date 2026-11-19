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

namespace GraphicsStructures { struct ExportValue { int d[12];   bool operator==(const ExportValue& o) const { return d[0] == o.d[0]; } bool operator<(const ExportValue& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00565BC0 std::_Rotate<GraphicsStructures::ExportValue*>
void* g_0_0 = (void*)(void(*)(GraphicsStructures::ExportValue*,GraphicsStructures::ExportValue*,GraphicsStructures::ExportValue*,int*,GraphicsStructures::ExportValue*))&std::_Rotate<GraphicsStructures::ExportValue*,int,GraphicsStructures::ExportValue >;
