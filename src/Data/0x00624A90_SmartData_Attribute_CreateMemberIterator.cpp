namespace ECBase {
template <class T> class ECDynArray {};
}
namespace GUI {
class GUIScreenshotInfo {};
}
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* owner) { ownerPtr = owner; index = 0; }
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* ownerPtr;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

void* __cdecl operator_new(unsigned int size);

// FUNCTION: 0x00624A90
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo*> >* p =
        (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo*> >*)operator_new(12);
    if (p != 0) {
        p->SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo*> >::PointerArrayMemberIteratorImpl((char*)this + 0xc);
        return p;
    }
    return 0;
}
