#include <vector>
class AbilityInstance;
namespace SmartData {
struct PointerMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class O> class Attribute {
public:
 virtual void OnNotify();
 virtual ~Attribute();
 int data[3];
 Attribute& operator=(const Attribute& o) { data[0]=o.data[0]; data[1]=o.data[1]; data[2]=o.data[2]; return *this; }
 bool operator==(const Attribute& o) const { return data[0]==o.data[0]; }
 bool operator<(const Attribute& o) const { return data[0]<o.data[0]; }
};
}
typedef SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
namespace std { template<> Attr* copy<Attr*, Attr*>(Attr*, Attr*, Attr*); }
namespace stdext { template<> Attr* unchecked_copy<Attr*, Attr*>(Attr*, Attr*, Attr*); }
// FUNCTION: 0x0062C190 std::vector<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator=
template class std::vector<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >;

