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
// FUNCTION: 0x00546890 std::_Fill<GraphicsStructures::ExportValue*>
void* g_0_0 = (void*)(void(*)(GraphicsStructures::ExportValue*,GraphicsStructures::ExportValue*,const GraphicsStructures::ExportValue&))&std::_Fill<GraphicsStructures::ExportValue*,GraphicsStructures::ExportValue >;
