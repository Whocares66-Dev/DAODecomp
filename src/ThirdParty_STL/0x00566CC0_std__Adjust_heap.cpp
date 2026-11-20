#include <algorithm>
namespace GraphicsStructures {
struct ExportValue { int row[12]; bool operator<(const ExportValue& other); };
}
struct Predicate { int value; bool operator()(GraphicsStructures::ExportValue& a, GraphicsStructures::ExportValue& b) const { return a < b; } };
// FUNCTION: 0x00566CC0 std::_Adjust_heap
template void std::_Adjust_heap(GraphicsStructures::ExportValue*, int, int, GraphicsStructures::ExportValue, Predicate);

