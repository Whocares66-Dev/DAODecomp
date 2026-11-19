namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> struct Attribute {
    int pad[1];
};
}

namespace std {
template<class T> struct allocator {};
template<class C, class A> bool operator==(const C& a, const void* b);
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
    bool operator==(void* other);
};
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;

// FUNCTION: 0x005E0890
bool ECBase::ECDynArray<AttrInt>::operator==(void* other)
{
    return std::operator==<ECBase::ECDynArray<AttrInt>, std::allocator<AttrInt> >(*this, other);
}
