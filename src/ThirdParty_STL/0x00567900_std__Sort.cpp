#include <algorithm>
#include <functional>
#include "GraphicsStructures/ExportValue.h"  // verified class header (tools/adopt.py)
namespace std {
template<> inline bool less<GraphicsStructures::ExportValue>::operator()(
    const GraphicsStructures::ExportValue& left,
    const GraphicsStructures::ExportValue& right) const
{
    return const_cast<GraphicsStructures::ExportValue&>(left).operator<(
        const_cast<GraphicsStructures::ExportValue*>(&right));
}
}
// FUNCTION: 0x00567900 std::_Sort<GraphicsStructures::ExportValue*,int>
template void std::_Sort(GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, int, std::less<GraphicsStructures::ExportValue>);
