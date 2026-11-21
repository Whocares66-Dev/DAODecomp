// Candidate for 0x00567430 std::_Sort_heap<GraphicsStructures::ExportValue*>. Check: python tools/daocheck.py <this file>
#include <algorithm>
#include <vector>
#include "GraphicsStructures/ExportValue.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {
   // 48 bytes, copied as 12 dwords
}

typedef bool (*ExportLess)(const GraphicsStructures::ExportValue&, const GraphicsStructures::ExportValue&);

// FUNCTION: 0x00567430 std::_Sort_heap<GraphicsStructures::ExportValue*>
template void std::_Sort_heap(GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, ExportLess);
