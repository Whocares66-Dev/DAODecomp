#pragma once

namespace Graphics
{
// GraphicsDriver primitive types: the index into D3DGraphicsDriver::s_primitiveTypeToD3D (0x00B2DC00), which
// CreateBatch, CreateBatchWithPrimitive and CreateIndexedBatch translate to the D3DPRIMITIVETYPE named here.
enum PrimitiveType
{
    PrimitiveTriangleList = 0,
    PrimitiveTriangleStrip = 1,
    PrimitiveTriangleFan = 2,
    PrimitiveLineList = 3,
    PrimitiveLineStrip = 4,
    PrimitivePointList = 5
};
} // namespace Graphics
