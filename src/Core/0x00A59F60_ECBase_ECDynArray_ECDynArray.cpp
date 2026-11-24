#include "Math/Vector4f.h"
namespace GraphicsStructures {
template<class T> struct Array {
    void* operator=(void* other);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    ECDynArray(void* other);
};
}

// FUNCTION: 0x00A59F60
ECBase::ECDynArray<Math::Vector4f>::ECDynArray(void* other)
{
    unk0 = 0;
    ((GraphicsStructures::Array<Math::Vector4f>*)this)->operator=(other);
}
