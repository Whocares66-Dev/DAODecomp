class HeroInfo;

namespace ECBase {
template <class T> class ECDynArray {};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberHolder {
public:
    MemberHolder(void* m) : member(m) {}
    void* member;
};

template <class T>
class PointerArrayMemberIteratorImpl : public MemberHolder {
public:
    PointerArrayMemberIteratorImpl(void* m) : MemberHolder(m) { unk8 = 0; }
    virtual ~PointerArrayMemberIteratorImpl();
    int unk8;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    void* CreateMemberIterator();
};
}

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x006CDB60
template <>
void* SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = operator_new(0xc);
    if (p != 0) {
        return new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo*>>((char*)this + 0xc);
    }
    return 0;
}
