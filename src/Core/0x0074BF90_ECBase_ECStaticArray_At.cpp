#include "Math/Vector4f.h"
namespace ECBase {
template <class T>
struct ECStaticArray {
    T* data;
    unsigned int count;
    static T s_default;
    void* At(unsigned int index);
};
}

// FUNCTION: 0x0074BF90
void* ECBase::ECStaticArray<Math::Vector4f>::At(unsigned int index)
{
    if (index >= count)
        return &s_default;
    return data + index;
}
