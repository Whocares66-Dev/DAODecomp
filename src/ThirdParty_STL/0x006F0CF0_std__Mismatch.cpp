// Candidate for 0x006F0CF0 std::_Mismatch<SmartData::Attribute<TlkString,...> const*, ...>.
// Standard-library instantiation: the real VC8 <algorithm>, element type is the 52-byte Attribute.
#include <algorithm>
#include <utility>

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
    int unk04[12];
    bool __cdecl operator==(const Attribute& other) const;
};
}

class TlkString {};

typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;

// FUNCTION: 0x006F0CF0 std::_Mismatch<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*,SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*>
template std::pair<const AttrT*, const AttrT*> std::_Mismatch(const AttrT*, const AttrT*, const AttrT*, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
