#include <algorithm>

namespace GraphicsStructures {
struct TriangleIndices16 { unsigned short a, b, c; };
}

// FUNCTION: 0x0058C9A0 std::fill<GraphicsStructures::TriangleIndices16*,GraphicsStructures::TriangleIndices16>
template void std::fill<GraphicsStructures::TriangleIndices16*, GraphicsStructures::TriangleIndices16>(GraphicsStructures::TriangleIndices16*, GraphicsStructures::TriangleIndices16*, const GraphicsStructures::TriangleIndices16&);
