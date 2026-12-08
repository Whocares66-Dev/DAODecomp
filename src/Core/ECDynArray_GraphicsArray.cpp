#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/Mesh.h"
#include "Math/Point4f.h"
#include "Math/Vector3f.h"
#include "Multithreading/SynchSafePointer.h"

typedef Multithreading::SynchSafePointer<GraphicsStructures::Mesh> MeshPointer;

// From src/Core/0x005728B0_ECBase_ECDynArray_At.cpp
// Not an ECDynArray member: the element block is read at +0, unchecked, as
// GraphicsStructures::Array keeps it (Object::FindTriggerVertexNearSegment
// 0x00543910 calls it on the trigger's Array<Vector3f> whose size it reads at +4).
// FUNCTION: 0x005728B0
template <> inline __declspec(noinline) Vector3f &GraphicsStructures::Array<Vector3f>::operator[](unsigned int index)
{
    return data[index];
}

extern __declspec(selectany) Vector3f &(GraphicsStructures::Array<Vector3f>::*const g_emit_ArrayVector3f_Index)(
    unsigned int) = &GraphicsStructures::Array<Vector3f>::operator[];

// From
// src/Core/0x00573200_ECBase_ECDynArray_ECDynArray_constECBase_ECDynArray.cpp
// FUNCTION: 0x00573200
template <> GraphicsStructures::Array<Math::Point4f>::Array(const Array &other) : data(0)
{
    operator=(other);
}
