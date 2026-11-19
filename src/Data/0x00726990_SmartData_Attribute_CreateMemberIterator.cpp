namespace GUI {
class Recipe;
}

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* p) : unk4(p), unk8(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* unk4;
    int unk8;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x00726990
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe*>>* p =
        new SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe*>>((char*)this + 0xc);
    return p;
}
