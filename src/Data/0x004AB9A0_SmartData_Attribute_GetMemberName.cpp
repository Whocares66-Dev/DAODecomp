class PRCInstalledContent;

namespace ECBase {
template <class T>
class ECDynArray {};
}

struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
class InternalStorage {};
class ObserverNotification {};

template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void* GetMemberName(unsigned int key);
    int pad[2];
    IndexedPointerMemberLookup<T> lookup;
};
}

// FUNCTION: 0x004AB9A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCInstalledContent*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
