#include <algorithm>
#include <functional>
namespace GraphicsStructures { struct ExportValue { int pad[12]; bool operator<(const ExportValue& other) const { return pad[0] < other.pad[0]; } }; }
// FUNCTION: 0x00567100 std::_Make_heap<GraphicsStructures::ExportValue*>
template void std::_Make_heap<GraphicsStructures::ExportValue*, int, GraphicsStructures::ExportValue, std::less<GraphicsStructures::ExportValue>>(GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, std::less<GraphicsStructures::ExportValue>, int*, GraphicsStructures::ExportValue*);
