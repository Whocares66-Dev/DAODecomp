namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> struct Attribute {
    int pad[1];
};
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;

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
    bool operator!=(void* other);
};
}

// FUNCTION: 0x0076A2A0
bool ECBase::ECDynArray<AttrInt>::operator!=(void* other)
{
    return !(*this == other);
}
