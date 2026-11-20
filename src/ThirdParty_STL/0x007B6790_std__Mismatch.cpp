// Candidate for 0x007B6790 std::_Mismatch<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*,SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <utility>
#include <algorithm>
#include <iterator>

namespace Stub { bool FloatAtC_Equal(const void* a, const void* b); }

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

// 16-byte element: a float value and padding (the real class has more bases; only its size and ==).
template<class T, class Lookup, class Storage, class Notify>
class Attribute {
public:
    T value;
    int pad[3];
    __forceinline friend bool operator==(const Attribute& a, const Attribute& b) { return Stub::FloatAtC_Equal(&a, &b); }
};
}

// FUNCTION: 0x007B6790 std::_Mismatch<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*,SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*>
template std::pair<const SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*, const SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*> std::_Mismatch<const SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*, const SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*, std::random_access_iterator_tag>(const SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*, const SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*, const SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
