#include "SmartData/ObserverNotification.h"
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};

template<class T, class A, class B, class C> struct Attribute { int pad[4]; };
}

namespace std {
template<class T> class allocator { public: int pad; };
template<class T, class A> class vector { public: int pad[4]; };
template<class T, class A> bool operator==(const vector<T, A>& a, const vector<T, A>& b);
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    bool operator==(const ECDynArray& other) const;
};
}

// FUNCTION: 0x007B6950
bool ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>::operator==(const ECDynArray& other) const
{
    typedef std::vector<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, std::allocator<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>> V;
    return std::operator==(*(const V*)this, *(const V*)&other);
}
