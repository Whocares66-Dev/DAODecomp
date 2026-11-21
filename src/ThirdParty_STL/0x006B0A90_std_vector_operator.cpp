#include <vector>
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
typedef SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
namespace std { template<> Attr* _Copy_opt<Attr*,Attr*,forward_iterator_tag>(Attr*,Attr*,Attr*,forward_iterator_tag,_Nonscalar_ptr_iterator_tag,_Range_checked_iterator_tag); }
// FUNCTION: 0x006B0A90 std::vector<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator=
template class std::vector<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >;

