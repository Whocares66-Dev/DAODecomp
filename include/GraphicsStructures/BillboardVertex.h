#pragma once
#include "Math/Float4.h"

namespace GraphicsStructures
{
// BuildBillboards (0x00534230) allocates 0x50 bytes per vertex and declares
// five FLOAT4 attributes at offsets 0, 16, 32, 48 and 64.
struct BillboardVertex
{
    Math::Float4 attributes[5];
};
} // namespace GraphicsStructures
