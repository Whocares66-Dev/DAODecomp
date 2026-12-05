#pragma once
#include "ECBase/ECDynArray.h"

namespace Renderer
{
class ObjectNodeLightReference;
}
namespace General
{
template <class T> class SafePointer;
}

namespace General
{
template <class T> class SafePointerList
{
  public:
    SafePointerList() : list(0)
    {
        strongCount = 0;
    }
    virtual ~SafePointerList();
    int ReleaseStrongReference();
    void AddReference(SafePointer<T> *ref, unsigned char weak);
    void RemoveReference(SafePointer<T> *ref, unsigned char weak);

    ECBase::ECDynArray<SafePointer<T> *> list; // +0x04, 16 bytes
    int strongCount;                           // +0x14
};
} // namespace General
