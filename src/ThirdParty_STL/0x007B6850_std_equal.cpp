#define _SECURE_SCL 1
#include <vector>
#include <utility>
#include <algorithm>
#include <iterator>

namespace Stub { bool FloatAtC_Equal(const void* a, const void* b); }

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class Lookup, class Storage, class Notify>
class Attribute {
public:
    T value;
    int pad[3];
    __forceinline friend bool operator==(const Attribute& a, const Attribute& b) { return Stub::FloatAtC_Equal(&a, &b); }
};
}

typedef SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;

// FUNCTION: 0x007B6850 std::_Equal<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*,SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*>
template bool std::_Equal<const Attr*, std::vector<Attr>::iterator>(const Attr*, const Attr*, std::vector<Attr>::iterator, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
