namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class A, class B, class C, class D> class Attribute;
}

namespace ECBase {
class ECString;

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
    bool operator==(const ECDynArray& other);
};
}

namespace std {
template<class T, class A> bool operator==(const ECBase::ECDynArray<T>& a, const ECBase::ECDynArray<T>& b);
}

// FUNCTION: 0x005E01B0
bool ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator==(const ECDynArray& other)
{
    return std::operator==<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,void>(*this, other);
}
