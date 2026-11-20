#include <algorithm>
#include <functional>
namespace GraphicsStructures { struct ExportValue { int pad[12]; bool operator<(const ExportValue& other) const; }; }
// FUNCTION: 0x00566B90 std::_Median<GraphicsStructures::ExportValue*>
template void std::_Median(GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, std::less<GraphicsStructures::ExportValue>);
