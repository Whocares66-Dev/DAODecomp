namespace std {
template<class T> class vector {
public:
 vector(const vector&);
 ~vector();
 int pad[4];
};
}
namespace ECBase { template<class T> class ECDynArray {}; }
namespace GUI { namespace GUIPaperdoll { class CharData; } }
namespace Messages { class Observable { public: virtual ~Observable(); int unk04; Observable() : unk04(0) {} }; }
namespace SmartData {
class IndexedPointerMemberLookup {};
class IAttribute { public: virtual void FindMember() = 0; virtual ~IAttribute(); };
class InternalStorage {
public:
 std::vector<unsigned int> value;
 InternalStorage(const std::vector<unsigned int>& other) : value(other) {}
};
class ObserverNotification : public Messages::Observable {
public:
 virtual ~ObserverNotification();
 ObserverNotification() {}
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public S, public N {
public:
 virtual void FindMember();
 Attribute(const Attribute& other);
 virtual ~Attribute();
};
}
// FUNCTION: 0x007BCFB0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : SmartData::InternalStorage(other.value), SmartData::ObserverNotification() {}



