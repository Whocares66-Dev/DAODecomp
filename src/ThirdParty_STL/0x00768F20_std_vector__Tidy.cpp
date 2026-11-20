#include <vector>
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void unknown();
    virtual ~Attribute();
    int data[3];
    bool operator==(const Attribute&) const;
    bool operator<(const Attribute&) const;
};
}
// FUNCTION: 0x00768F20 std::vector<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::_Tidy
template class std::vector<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >;
