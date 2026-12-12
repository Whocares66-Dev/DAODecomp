#pragma once
#include "Math/VectorUA4f.h"

namespace GraphicsStructures
{
// BuildBillboards (0x00534230) allocates 0x50 bytes per vertex and declares
// five FLOAT4 attributes at offsets 0, 16, 32, 48 and 64.
struct BillboardVertex
{
    Math::VectorUA4f attributes[5];
};
} // namespace GraphicsStructures
