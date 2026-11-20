#include <vector>
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class O> class Attribute {
public:
    virtual void OnNotify();
    virtual ~Attribute();
    int data[3];
    bool operator==(const Attribute& o) const { return data[0] == o.data[0]; }
    bool operator<(const Attribute& o) const { return data[0] < o.data[0]; }
};
}
// FUNCTION: 0x007B4A30 std::vector<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::_Destroy
template class std::vector<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >;
