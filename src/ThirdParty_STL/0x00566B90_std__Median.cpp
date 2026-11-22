#include <algorithm>
#include <functional>
#include "GraphicsStructures/ExportValue.h"  // verified class header (tools/adopt.py)
// Adapt the standard comparator to the verified mutable, pointer-taking operator.
namespace std {
template<> __forceinline bool less<GraphicsStructures::ExportValue>::operator()(
    const GraphicsStructures::ExportValue& left,
    const GraphicsStructures::ExportValue& right) const
{
    return const_cast<GraphicsStructures::ExportValue&>(left).operator<(
        const_cast<GraphicsStructures::ExportValue*>(&right));
}
}
// FUNCTION: 0x00566B90 std::_Median<GraphicsStructures::ExportValue*>
template void std::_Median(GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, std::less<GraphicsStructures::ExportValue>);

