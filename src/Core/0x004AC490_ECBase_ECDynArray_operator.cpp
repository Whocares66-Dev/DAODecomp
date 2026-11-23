#include "ECBase/ECString.h"
#include <vector>

namespace std {
template<> vector<ECBase::ECString>& vector<ECBase::ECString>::operator=(const vector<ECBase::ECString>&);
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray& operator=(const ECDynArray& other);
};
}

// FUNCTION: 0x004AC490
ECBase::ECDynArray<ECBase::ECString>& ECBase::ECDynArray<ECBase::ECString>::operator=(const ECDynArray& other)
{
    std::vector<ECString>::operator=(other);
    return *this;
}
