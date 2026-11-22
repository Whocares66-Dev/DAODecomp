#include "ECBase/ECString.h"

namespace ECBase {
template<class T> struct ECDynArray {
    int pad[2];
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
};
}

namespace std {
template<> struct pair<wstring, ECBase::ECDynArray<ECBase::ECString> > {
    wstring first;
    ECBase::ECDynArray<ECBase::ECString> second;
    pair(const pair& other);
    ~pair();
};
}

// FUNCTION: 0x006F1580
std::pair<std::wstring, ECBase::ECDynArray<ECBase::ECString> >::pair(const std::pair<std::wstring, ECBase::ECDynArray<ECBase::ECString> >& other)
    : first(other.first), second(other.second)
{
}

