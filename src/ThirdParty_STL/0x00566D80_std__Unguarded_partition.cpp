#include <algorithm>
#include <functional>
namespace GraphicsStructures { struct ExportValue { int pad[12]; bool operator<(const ExportValue& other) const; }; }
// FUNCTION: 0x00566D80 std::_Unguarded_partition<GraphicsStructures::ExportValue*>
template std::pair<GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*> std::_Unguarded_partition(GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, std::less<GraphicsStructures::ExportValue>);
