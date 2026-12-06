#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "Math/VectorUA4f.h"

namespace ECBase
{
template <> ECDynArray<Math::VectorUA4f> &ECDynArray<Math::VectorUA4f>::Assign(const ECDynArray<Math::VectorUA4f> &);

template <>
__forceinline void ECDynArrayCopyAssign(ECDynArray<Math::VectorUA4f> &dst, const ECDynArray<Math::VectorUA4f> &src)
{
    dst.Assign(src);
}

} // namespace ECBase

// FUNCTION: 0x004F3720 ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray
template ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray(const ECDynArray &);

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

// FUNCTION: 0x004F3CE0 ECBase::ECDynArray<Math::VectorUA4f>::operator=
template ECBase::ECDynArray<Math::VectorUA4f> &ECBase::ECDynArray<Math::VectorUA4f>::operator=(const ECDynArray &);
