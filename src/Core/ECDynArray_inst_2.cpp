#include <vector>
#include <utility>
#include "Multithreading/SynchSafePointer.h"
#include "GraphicsStructures/Array.h"
#include "Math/Vector4f.h"

// From src/Core/0x004F3BA0_Core_VectorClear.cpp
namespace Core
{
template <class T> struct VecOwner : public std::vector<T>
{
    void VectorClear(bool freeStorage);
};

// FUNCTION: 0x004F3BA0
template <class T> void VecOwner<T>::VectorClear(bool freeStorage)
{
    if (freeStorage)
    {
        this->clear();
        std::vector<T>().swap(*this);
        return;
    }
    if (!this->empty())
    {
        this->resize(0);
    }
}

struct Elem8
{
    int a;
    int b;
};
template struct VecOwner<Elem8>;
} // namespace Core

// From src/Core/0x00568430_ECBase_ECDynArray_operator.cpp
namespace Multithreading
{
}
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
