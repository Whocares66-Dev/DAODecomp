#include "SmartData/ObserverNotification.h"
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};

template<class T, class A, class B, class C> class Attribute {
public:
    int pad0;
};
}

namespace std {
template<class T> class vector {
public:
    void _Tidy();
    int pad0[4];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int count);
    ~ECDynArray() { ((std::vector<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >*)this)->_Tidy(); }
    void* operator=(const ECDynArray& other);
    static void Clear(char release, void* dest);
    int pad0[4];
};
}

// FUNCTION: 0x0062E250
void ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::Clear(char release, void* dest)
{
    *(ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >*)dest = ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >(0);
}
