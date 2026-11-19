struct PartyPickerEntry;

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
class InternalStorage {};
class ObserverNotification {};
class IndexedPointerMemberLookup {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* owner) : owner(owner), index(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* owner;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    char pad0[0xc];
};
}

// FUNCTION: 0x00632400
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyPickerEntry*> >((char*)this + 0xc);
}
