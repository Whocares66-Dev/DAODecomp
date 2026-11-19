namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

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
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual unsigned int GetMemberCount();
    int unk04[3];
    int first10;
    int last14;
};
}

// FUNCTION: 0x006F0E50
template <>
unsigned int SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    if (first10 == 0) {
        return 0;
    }
    return (last14 - first10) / 0x34;
}
