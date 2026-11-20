namespace std {
template<class T> class vector {
public:
    vector(const vector&);
    ~vector();
    int pad[4];
};
}
class ConversationRecord;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace Messages { class Observable { public: virtual ~Observable() {} virtual void AddObserver(); int unk04; Observable() : unk04(0) {} }; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
template<class T> class IndexedPointerMemberLookup {
public:
    __forceinline IndexedPointerMemberLookup(const void* other) {
        ((std::vector<unsigned int>*)((char*)this))->std::vector<unsigned int>::vector(*(const std::vector<unsigned int>*)((const char*)other + 12));
    }
};
class InternalStorage {};
class ObserverNotification : public Messages::Observable {};
template<class T, template<class> class L, class S, class N>
class Attribute : public IAttribute, public L<T>, public N {
public:
    Attribute(const Attribute& other);
    virtual void FindMember();

    int unk0C[4];
};
}
// FUNCTION: 0x006F6E20
template<> SmartData::Attribute<ECBase::ECDynArray<ConversationRecord*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationRecord*> >(&other), ObserverNotification() {}



