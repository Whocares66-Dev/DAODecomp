// Candidate for 0x0062BB00 std::_Mismatch over SmartData::Attribute<AbilityInstance*,...>.
#include <algorithm>
#include <utility>

class AbilityInstance;
namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk[4];

};
template <class T, class L, class S, class N>
bool operator==(Attribute<T, L, S, N>& a, Attribute<T, L, S, N>& b);
}

typedef SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;

// FUNCTION: 0x0062BB00 std::_Mismatch<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>
template std::pair<AttrT*, AttrT*> std::_Mismatch(AttrT*, AttrT*, AttrT*, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);


