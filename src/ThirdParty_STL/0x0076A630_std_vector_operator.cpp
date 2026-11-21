#include <algorithm>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class O> class Attribute {
public:
    virtual void OnNotify();
    virtual ~Attribute();
    int data[3];
    bool operator==(const Attribute& o) const { return data[0] == o.data[0]; }
    bool operator<(const Attribute& o) const { return data[0] < o.data[0]; }
};
}
typedef SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Elem;
namespace std { template<> Elem* copy<Elem*, Elem*>(Elem*, Elem*, Elem*); }
namespace stdext { template<> Elem* unchecked_copy<Elem*, Elem*>(Elem*, Elem*, Elem*); }
#include <vector>
// FUNCTION: 0x0076A630 std::vector<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator=
template class std::vector<Elem>;
