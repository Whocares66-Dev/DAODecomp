#include <LocString.h>
namespace std {
template<class T> struct vector {
    void resize(unsigned int n, T v);
};
}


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
    void resize(unsigned int count);
    T* first;
    T* last;
};
}

typedef SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;

// FUNCTION: 0x006F12C0
void ECBase::ECDynArray<AttrT>::resize(unsigned int count)
{
    std::vector<AttrT>* self = (std::vector<AttrT>*)this;
    self->resize(count, AttrT(LocString()));
}
