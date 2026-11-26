#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
#include <vector>
#include <utility>
#include "Multithreading/SynchSafePointer.h"
#include "GraphicsStructures/Array.h"
#include "Math/Vector4f.h"

// From src/Core/0x004F2F90_ECBase_ECDynArray_clear.cpp
namespace Math
{

}

void _invalid_parameter_noinfo();
Math::VectorUA4f* __cdecl _Copy_opt(Math::VectorUA4f* first, Math::VectorUA4f* last, Math::VectorUA4f* dest);

namespace ECBase
{
template <class T> class ECDynArray
{
public:
    void clear();
    int pad0;
    T* first;
    T* last;
};
}

// FUNCTION: 0x004F2F90
template <> void ECBase::ECDynArray<Math::VectorUA4f>::clear()
{
    Math::VectorUA4f* end = last;
    if (!(first <= last)) {
        _invalid_parameter_noinfo();
    }
    Math::VectorUA4f* begin = first;
    if (begin > last) {
        _invalid_parameter_noinfo();
    }
    if (begin != end) {
        last = _Copy_opt(end, last, begin);
    }
}

// From src/Core/0x004F3BA0_Core_VectorClear.cpp
namespace Core
{
template <class T> struct VecOwner : public std::vector<T> {
    void VectorClear(bool freeStorage);
};

// FUNCTION: 0x004F3BA0
template <class T> void VecOwner<T>::VectorClear(bool freeStorage)
{
    if (freeStorage) {
        this->clear();
        std::vector<T>().swap(*this);
        return;
    }
    if (!this->empty()) {
        this->resize(0);
    }
}

struct Elem8 {
    int a;
    int b;
};
template struct VecOwner<Elem8>;
}

// From src/Core/0x00568430_ECBase_ECDynArray_operator.cpp
namespace Multithreading
{
}
// FUNCTION: 0x00568430 std::vector<Multithreading::SynchSafePointer<int> >::operator=
template class std::vector<Multithreading::SynchSafePointer<int> >;

// From src/Core/0x005728B0_ECBase_ECDynArray_At.cpp
// Not an ECDynArray member: the element block is read at +0, unchecked, as GraphicsStructures::Array keeps it
// (Object::FindTriggerVertexNearSegment 0x00543910 calls it on an Array<Math::Vector4f> whose size it reads at +4).
// FUNCTION: 0x005728B0
template <> Math::Vector4f& GraphicsStructures::Array<Math::Vector4f>::operator[](unsigned int index)
{
    return data[index];
}
