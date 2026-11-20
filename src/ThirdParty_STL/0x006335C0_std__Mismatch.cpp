// Standard-library _Mismatch instantiation for the 16-byte bool Attribute.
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
    int unk04[3];
    bool __cdecl operator==(const Attribute& other) const;
};
}

typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;

// FUNCTION: 0x006335C0 std::_Mismatch<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*,SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*>
template std::pair<const AttrT*, const AttrT*> std::_Mismatch(const AttrT*, const AttrT*, const AttrT*, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
