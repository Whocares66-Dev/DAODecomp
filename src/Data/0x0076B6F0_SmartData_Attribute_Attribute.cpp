namespace std {
template<class T> class vector {
public:
    vector(const vector&);
    ~vector();
    int pad[3];
};
}
namespace Messages { class Observable { public: Observable() : observers(0) {} virtual ~Observable(); int observers; }; }
namespace SmartData {
class IAttribute { public: IAttribute() {} virtual ~IAttribute(); };
class ObserverNotification : public Messages::Observable { public: ObserverNotification() {} virtual ~ObserverNotification(); };
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
template<class T, class L, class S, class N> class Attribute;
}
namespace ECBase { template<class T> class ECDynArray {}; }

namespace SmartData {
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public std::vector<Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification> >, public ObserverNotification {
public:
    Attribute(void* other);
    virtual ~Attribute();
};
}
// FUNCTION: 0x0076B6F0
template<>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other)
    : std::vector<Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification> >(*(std::vector<Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification> >*)((char*)other + 12)) {}



