#include "Math/Vector4f.h"
namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    void* At(unsigned int index);
};
}

// FUNCTION: 0x005728B0
void* ECBase::ECDynArray<Math::Vector4f>::At(unsigned int index)
{
    return first + index;
}
