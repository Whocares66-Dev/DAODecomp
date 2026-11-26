#include "SmartData/ObserverNotification.h"
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};

template<class T, class L, class S, class N> struct Attribute {
    int pad[4];
};
}

namespace std {
template<class T> struct vector {
    void* operator=(const void* other);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void* operator=(const void* other);
};
}

// FUNCTION: 0x0076A8D0
void* ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::operator=(const void* other)
{
    std::vector<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::operator=(other);
    return this;
}
