#include <algorithm>
#include <functional>
#include "GraphicsStructures/ExportValue.h"
namespace GraphicsStructures {
inline bool operator<(const ExportValue& left, const ExportValue& right) {
    return left.irow[0] < right.irow[0];
}
}
namespace std {
// FUNCTION: 0x00567100 std::_Make_heap<GraphicsStructures::ExportValue*>
template<> void _Make_heap<GraphicsStructures::ExportValue*, int, GraphicsStructures::ExportValue, less<GraphicsStructures::ExportValue> >(
    GraphicsStructures::ExportValue* first, GraphicsStructures::ExportValue* last,
    less<GraphicsStructures::ExportValue> pred, int*, GraphicsStructures::ExportValue*)
{
    int bottom = last - first;
    for (int hole = bottom / 2; 0 < hole; ) {
        --hole;
        _Adjust_heap(first, hole, bottom, *(first + hole), pred);
    }
}
}
