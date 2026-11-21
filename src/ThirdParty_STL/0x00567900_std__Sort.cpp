#include <algorithm>
#include <functional>
namespace GraphicsStructures { struct ExportValue { int data[12]; bool operator<(const ExportValue& other) const; }; }
// FUNCTION: 0x00567900 std::_Sort<GraphicsStructures::ExportValue*,int>
template void std::_Sort(GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, int, std::less<GraphicsStructures::ExportValue>);
