namespace std {
template<class T> class vector {
public:
 vector(const vector&);
 void _Tidy() throw();
 ~vector() { _Tidy(); }
 int pad[3];
};
}
class CodexGroup;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace Messages { class Observable { public: Observable() : unk04(0) {} virtual ~Observable(); virtual void AddObserver(); int unk04; }; }
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class IAttribute { public: virtual void FindMember() = 0; virtual ~IAttribute() {} };

class ObserverNotification : public Messages::Observable {
public:
 ObserverNotification() {}

};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public std::vector<unsigned int>, public ObserverNotification {
public:
 Attribute(void* other);
 virtual void FindMember();
 virtual ~Attribute();
};
}
// FUNCTION: 0x006F6CA0
template<>
SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : std::vector<unsigned int>(*(std::vector<unsigned int>*)((char*)other + 12)) {}




