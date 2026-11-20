class TlkString {};
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void unk0();
    virtual ~Attribute();
    Attribute& operator=(const Attribute&);
    int pad[12];
};
}
typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
#include <algorithm>
namespace stdext { template<> Attr* unchecked_copy<Attr*, Attr*>(Attr*, Attr*, Attr*); }
#include <vector>
// FUNCTION: 0x006EFF60 std::vector<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::erase
template class std::vector<Attr>;

