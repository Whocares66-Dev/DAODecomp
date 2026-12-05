// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /Z7
#include "PCH/CorePCH.h"
#include "GraphicsStructures/Array.h"
#include "Math/PointUA4f.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include <string.h>

// FUNCTION: 0x00A59F60
template <> GraphicsStructures::Array<Math::Vector4f>::Array(const Array &other)
{
    data = 0;
    *this = other;
}

// FUNCTION: 0x00A59F80
template <> GraphicsStructures::Array<Math::PointUA4f>::~Array()
{
    delete[] data;
}

// FUNCTION: 0x00A5A0B0
template <>
inline __declspec(noinline) void GraphicsStructures::Array<Math::PointUA4f>::PushBack(const Math::PointUA4f &value)
{
    if (size == capacity)
    {
        double grown = capacity != 0 ? (double)(float)capacity * 1.4140000343322754 : 16.0;
        SetCapacity((unsigned int)grown);
    }
    Math::PointUA4f *dest = data + size;
    ++size;
    dest->x = value.x;
    dest->y = value.y;
    dest->z = value.z;
    dest->w = value.w;
}

extern __declspec(selectany) void (GraphicsStructures::Array<Math::PointUA4f>::*const g_emit_ArrayPointUA4f_PushBack)(
    const Math::PointUA4f &) = &GraphicsStructures::Array<Math::PointUA4f>::PushBack;

// FUNCTION: 0x00A5A840
template <> GraphicsStructures::Array<Math::PointUA4f>::Array(const Array &other)
{
    data = 0;
    *this = other;
}

// Folded with GraphicsStructures::Array<Vector3f>::operator= (0x00A59E50).
template <>
GraphicsStructures::Array<Math::Vector4f> &GraphicsStructures::Array<Math::Vector4f>::operator=(const Array &other)
{
    size = other.size;
    capacity = other.capacity;
    if (data != 0)
    {
        delete[] data;
    }
    memcpy((void *)(data = reinterpret_cast<Math::Vector4f *>(new Vector3f[other.capacity])), other.data,
           size * sizeof(*data));
    return *this;
}
