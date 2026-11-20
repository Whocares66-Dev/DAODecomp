struct Guard {
    Guard() {}
    ~Guard();
};

namespace ECBase {
class ECString;
}

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class A, class B, class C, class D> class Attribute {
public:
    int pad[4];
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

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;

// FUNCTION: 0x005E3560
ECBase::ECDynArray<AttrT>::ECDynArray(unsigned int count)
    : first(0), last(0), end(0)
{
    if (count > 0) {
        resize(count);
    }
}
