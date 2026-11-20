// Candidate for 0x00567170 std::_Pop_heap_0<GraphicsStructures::ExportValue*>. Check: python tools/daocheck.py <this file>
// Best so far (score 68): the header's _Pop_heap with the 6-argument form. The original takes
// (First, Last, Pred) and is the header's _Pop_heap_0 (algorithm line 2155): see the notes in result.json.

#include <algorithm>
#include <vector>

namespace GraphicsStructures {
struct ExportValue { int d[12]; };   // 48 bytes, copied as 12 dwords
}

typedef bool (*ExportLess)(const GraphicsStructures::ExportValue&, const GraphicsStructures::ExportValue&);

// FUNCTION: 0x00567170 std::_Pop_heap_0<GraphicsStructures::ExportValue*>
template void std::_Pop_heap_0<GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue, ExportLess>(
    GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, ExportLess, GraphicsStructures::ExportValue*);
