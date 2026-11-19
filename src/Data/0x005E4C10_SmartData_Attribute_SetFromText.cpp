namespace std {
template <class T>
class vector {
public:
    void _Tidy();
};
class wstring {
public:
    int pad[7];
};
}

struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedMemberLookup {};

template <class T, class L, class S, class N>
class Attribute;

template <class T>
void ArrayFromText(void* text, void* dst);

typedef Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification> AttrUInt;
typedef Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> AttrInt;
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    ECDynArray(const ECDynArray& source);
    ~ECDynArray() { ((std::vector<SmartData::AttrUInt>*)this)->_Tidy(); }
    int pad[4];
};
}

namespace SmartData {
template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(void* v);
    void SetFromText(void* text);
    int unk04;
};
}

typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::AttrInt>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> OuterAttr;

// FUNCTION: 0x005E4C10
template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::AttrInt>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECDynArray<SmartData::AttrInt> local(*(ECBase::ECDynArray<SmartData::AttrInt>*)((Stub*)this)->GetAddress_0xC());
    SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::AttrInt>>(text, &local);
    ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)this)->vf54(&local);
}
