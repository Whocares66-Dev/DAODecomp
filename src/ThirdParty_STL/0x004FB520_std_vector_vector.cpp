#include <LocString.h>

struct Guard {
    Guard() {}
    ~Guard();
};


namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class TlkString;
template<class A, class B, class C, class D> class Attribute {
public:
    Attribute(const LocString& tlkString);
    Attribute(const Attribute& other);
    int pad[13];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int count);
    void resize(unsigned int count);
    int pad0;
    T* first;
    T* last;
    T* end;
    Guard guard;
};
}

typedef SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;

// FUNCTION: 0x004FB520
ECBase::ECDynArray<AttrT>::ECDynArray(unsigned int count)
    : first(0), last(0), end(0)
{
    if (count > 0) {
        resize(count);
    }
}
