namespace std {
template<class T> class vector {
public:
 vector(const vector&);
 void _Tidy() throw();
 ~vector() { _Tidy(); }
 int pad[3];
};
}
namespace ECBase { template<class T> class ECDynArray {}; }
namespace GUI { class Recipe; }
namespace Messages { class Observable { public: Observable() : observers(0) {} virtual ~Observable(); virtual void AddObserver(); int observers; }; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute() {} };
class InternalStorage {};
class ObserverNotification : public Messages::Observable {};
class IndexedPointerMemberLookup {};

template<class T, class L, class S, class N>
class Attribute : public IAttribute, public std::vector<unsigned int>, public ObserverNotification {
public:
 Attribute(void* other);
 virtual void FindMember();
 virtual ~Attribute();
};
}
// FUNCTION: 0x007275C0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other)
 : std::vector<unsigned int>(*(std::vector<unsigned int>*)((char*)other + 0xc)), ObserverNotification() {}


