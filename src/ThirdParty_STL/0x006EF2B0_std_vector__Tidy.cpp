#include <vector>

struct TlkString { int a, b; };
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N>
struct Attribute {
    virtual void unk0();
    virtual ~Attribute();
    char pad[0x30];
};
}

typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Elem;

// FUNCTION: 0x006EF2B0 std::vector<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::_Tidy
template class std::vector<Elem>;
