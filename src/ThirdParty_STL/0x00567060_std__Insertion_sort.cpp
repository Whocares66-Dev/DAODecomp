#include <algorithm>
#include "GraphicsStructures/ExportValue.h"  // verified class header (tools/adopt.py)
struct Less {
    bool operator()(GraphicsStructures::ExportValue& a, GraphicsStructures::ExportValue& b) const { return a < &b; }
};
// FUNCTION: 0x00567060 std::_Insertion_sort<GraphicsStructures::ExportValue*>
template void std::_Insertion_sort(GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, Less);
