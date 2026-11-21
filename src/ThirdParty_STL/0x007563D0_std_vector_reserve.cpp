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
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Elem;
// FUNCTION: 0x007563D0 std::vector<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::reserve
template class std::vector<Elem>;
