#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/Mesh.h"
#include "Math/Point4f.h"
#include "Math/Vector4f.h"
#include "Multithreading/SynchSafePointer.h"

namespace Renderer
{
struct LightState;

}

typedef Multithreading::SynchSafePointer<GraphicsStructures::Mesh> MeshPointer;

// From src/Core/0x005728B0_ECBase_ECDynArray_At.cpp
// Not an ECDynArray member: the element block is read at +0, unchecked, as
// GraphicsStructures::Array keeps it (Object::FindTriggerVertexNearSegment
// 0x00543910 calls it on an Array<Math::Vector4f> whose size it reads at +4).
// FUNCTION: 0x005728B0
template <>
inline __declspec(noinline) Math::Vector4f &GraphicsStructures::Array<Math::Vector4f>::operator[](unsigned int index)
{
    return data[index];
}

extern __declspec(selectany) Math::Vector4f &(
    GraphicsStructures::Array<Math::Vector4f>::*const g_emit_ArrayVector4f_Index)(unsigned int) =
    &GraphicsStructures::Array<Math::Vector4f>::operator[];

// From
// src/Core/0x00573200_ECBase_ECDynArray_ECDynArray_constECBase_ECDynArray.cpp
// FUNCTION: 0x00573200
template <> GraphicsStructures::Array<Math::Point4f>::Array(const Array &other) : data(0)
{
    operator=(other);
}

// From src/Core/0x00573250_ECBase_ECDynArray_ECDynArray.cpp
// FUNCTION: 0x00573250
template <> GraphicsStructures::Array<GraphicsStructures::Array<Math::Vector4f> >::~Array()
{
    if (data)
    {
        delete[] data;
    }
}

// FUNCTION: 0x00573280 ECBase::ECDynArray<Renderer::LightState* >::At
template void *ECBase::ECDynArray<Renderer::LightState *>::At(unsigned int);

// FUNCTION: 0x00574CB0 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh>>::Back
template MeshPointer &ECBase::ECDynArray<MeshPointer>::Back();
