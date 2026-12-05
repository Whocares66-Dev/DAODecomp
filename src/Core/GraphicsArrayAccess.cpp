#include "PCH/CorePCH.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/Splat.h"
#include "Math/Vector3.h"

// FUNCTION: 0x0053DD10
template <>
GraphicsStructures::Splat &GraphicsStructures::Array<GraphicsStructures::Splat>::operator[](unsigned int index)
{
    return data[index];
}

// FUNCTION: 0x0053DD20
template <> inline __declspec(noinline) Vector3 &GraphicsStructures::Array<Vector3>::operator[](unsigned int index)
{
    return data[index];
}

extern __declspec(selectany) Vector3 &(GraphicsStructures::Array<Vector3>::*const g_emit_ArrayVector3_Index)(
    unsigned int) = &GraphicsStructures::Array<Vector3>::operator[];
