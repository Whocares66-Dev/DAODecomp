#include "Math/Vector4f.h"
namespace ECBase {
template<class T> class ECDynArray {
public:
    ~ECDynArray();
    T* data;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x00573250
template<> ECBase::ECDynArray<ECBase::ECDynArray<Math::Vector4f> >::~ECDynArray()
{
    if (data) {
        delete[] data;
    }
}
