#include "SmartData/ObserverNotification.h"
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};

template<class T, class L, class S, class N> struct Attribute {
    int pad[4];
};
}

__forceinline void* operator new(unsigned int, void* p) throw() { return p; }

namespace std {
template<class T> struct vector {
    int pad[4];
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray() {}
    ECDynArray(unsigned int count);
    void* operator=(const void* other);
};
}

// FUNCTION: 0x0076B830
void ClearAndFree(void* unused, void* array)
{
    typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> T;
    ((ECBase::ECDynArray<T>*)array)->operator=(&ECBase::ECDynArray<T>(0));
}
