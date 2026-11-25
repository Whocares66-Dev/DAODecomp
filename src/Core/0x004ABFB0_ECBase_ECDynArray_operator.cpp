// Candidate for 0x004ABFB0 ECBase::ECDynArray<ECBase::ECString>::operator==.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    T* m_end;
    bool operator==(void* other);
};
}

namespace std {
template<class T, class A> bool operator==(const T& left, const A& right);
}

// FUNCTION: 0x004ABFB0
bool ECBase::ECDynArray<ECBase::ECString>::operator==(void* other)
{
    typedef ECBase::ECDynArray<ECBase::ECString> Arr;
    return std::operator==(*this, *(Arr*)other);
}
