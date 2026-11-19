struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
class IAttribute;
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
}

namespace ECBase {
template <class T>
class ECHashParams {};

template <class K, class V, class P>
class ECHashMap {
public:
    static void __cdecl Insert(void* map, unsigned int key, void* value);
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
    void AddMember(unsigned int key, void* value);
    int unk04[2];
};
}

// FUNCTION: 0x00413370
template <>
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::AddMember(unsigned int key, void* value)
{
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >::Insert(((Stub*)this)->GetAddress_0xC(), key, value);
    this->vf24();
}
