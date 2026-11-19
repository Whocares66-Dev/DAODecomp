void* operator_new(unsigned int size);

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedMemberLookup {};

template <class T, class L, class S, class N>
class Attribute;
}

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {

template <class T>
class ArrayMemberIteratorImpl {
public:
    virtual ~ArrayMemberIteratorImpl() {}
    ArrayMemberIteratorImpl(void* c) : container(c), index(0) {}
    void* container;
    int index;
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
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void* CreateMemberIterator();
};

}

// FUNCTION: 0x0076A220
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>>* p =
        new SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>>((char*)this + 0xc);
    return p;
}
