namespace std { template<class T> class vector { public: vector(const vector&); ~vector(); int pad[4]; }; }
namespace ECBase { template<class T> class ECDynArray {}; }
class PartyTacticEntry;
namespace SmartData {
class IAttribute { public: virtual void FindMember() = 0; virtual ~IAttribute(); };
class IndexedPointerMemberLookup {};
class InternalStorage {
public:
    __forceinline InternalStorage(const void* other) {
        ((std::vector<unsigned int>*)((char*)this + 4))->std::vector<unsigned int>::vector(*(const std::vector<unsigned int>*)((const char*)other + 12));
        *(int*)((char*)this) = 0;
    }
};
class ObserverNotification : public InternalStorage {
public:
    virtual ~ObserverNotification();
    int unk04;
    __forceinline ObserverNotification(const void* other) : InternalStorage(other) {}
};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public N {
public:
    virtual void FindMember();
    int value[4];
    Attribute(const Attribute& other);
};
}
// FUNCTION: 0x007B0A00
template<> SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : SmartData::ObserverNotification(&other) {}


