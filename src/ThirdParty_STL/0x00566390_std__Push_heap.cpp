#include <algorithm>
namespace GraphicsStructures {
struct ExportValue {
    int row[12];
    bool operator<(const ExportValue& other);
};
}
// FUNCTION: 0x00566390 std::_Push_heap<GraphicsStructures::ExportValue*,int,GraphicsStructures::ExportValue>
template void std::_Push_heap(GraphicsStructures::ExportValue*, int, int, GraphicsStructures::ExportValue);
