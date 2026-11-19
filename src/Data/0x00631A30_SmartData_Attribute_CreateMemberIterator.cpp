void* __cdecl operator_new(unsigned int size);

namespace ECBase {
class ECDynArray {};
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class ObjectIDArrayIteratorImpl {
public:
    ObjectIDArrayIteratorImpl(void* owner) : unk04(owner), unk08(0) {}
    virtual ~ObjectIDArrayIteratorImpl() {}
    void* unk04;
    int unk08;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    int unk00[3];
};
}

inline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x00631A30
template <>
void* SmartData::Attribute<ECBase::ECDynArray, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* mem = operator_new(12);
    if (mem != 0) {
        return new (mem) ObjectIDArrayIteratorImpl((char*)this + 0xc);
    }
    return 0;
}
