#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {

}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    T* m_end;
    void Assign(const ECDynArray& other);
    ECDynArray& operator=(const ECDynArray& other);
};
}

// FUNCTION: 0x004F3CE0
ECBase::ECDynArray<Math::VectorUA4f>& ECBase::ECDynArray<Math::VectorUA4f>::operator=(const ECDynArray& other)
{
    Assign(other);
    return *this;
}
