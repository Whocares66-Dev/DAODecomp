#include <memory>
namespace SmartData {
struct PointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const Attribute& other) throw();
    int data[4];
};
}
class AbilityInstance;
typedef SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x0062A2C0 std::_Uninit_copy<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>
template Attr* std::_Uninit_copy(Attr*, Attr*, Attr*, std::allocator<Attr>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
