#include <vector>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class O> class Attribute {
public:

    ~Attribute();
    int data[4];
    Attribute& operator=(const Attribute& o) { data[0]=o.data[0]; data[1]=o.data[1]; data[2]=o.data[2]; data[3]=o.data[3]; return *this; }
    bool operator==(const Attribute& o) const { return data[0] == o.data[0]; }
    bool operator<(const Attribute& o) const { return data[0] < o.data[0]; }
};
}
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Elem;
// FUNCTION: 0x00633920 std::vector<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator=
template class std::vector<Elem>;
