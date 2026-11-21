#include <vector>
namespace ECBase { class ECString; }
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    int data[10];
    ~Attribute();
    bool operator==(const Attribute& rhs) const { return data[0] == rhs.data[0]; }
    bool operator<(const Attribute& rhs) const { return data[0] < rhs.data[0]; }
};
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Element;
// FUNCTION: 0x005E0920 std::vector<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::resize
template class std::vector<Element>;
