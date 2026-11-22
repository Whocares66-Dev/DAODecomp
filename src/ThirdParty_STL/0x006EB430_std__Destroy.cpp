// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /Gz
// The packet proves callee cleanup; instantiate the VC8 template with stdcall as the default.
#include <memory>
class TlkString;
namespace SmartData {
class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class Lookup, class Storage, class Notification> class Attribute {
public:
    virtual void vf00();
    virtual ~Attribute();
};
}
typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttributeType;
// FUNCTION: 0x006EB430 std::_Destroy
template void std::_Destroy<AttributeType>(AttributeType*);


