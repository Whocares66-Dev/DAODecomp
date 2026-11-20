namespace std { template<class T> class vector { public: vector(const vector&); ~vector() { _Tidy(); } void _Tidy() throw(); int pad[4]; }; }
namespace GUI { class GeneralScoreboardEntry; }
namespace ECBase { template<class T> class ECDynArray {}; }
namespace Messages { class Observable { public: Observable() : observers(0) {} virtual ~Observable(); int observers; }; }
namespace SmartData {
class IndexedPointerMemberLookup {}; class InternalStorage {};
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute() {} };
class ObserverNotification : public Messages::Observable {};
class Storage { public: Storage(void* p) : value(*(std::vector<unsigned int>*)((char*)p + 12)) {} std::vector<unsigned int> value; };
template<class T, class L, class S, class N> class Attribute : public IAttribute, public Storage, public ObserverNotification { public: Attribute(void* p); virtual void FindMember(); virtual ~Attribute(); };
}
// FUNCTION: 0x0072D6B0
template<> SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* p) : Storage(p) {}
