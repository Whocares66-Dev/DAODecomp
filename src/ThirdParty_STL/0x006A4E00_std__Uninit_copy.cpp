#include <memory>
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N>
class Attribute {
public:
    int data[4];
    Attribute(const Attribute& other) throw();
};
}
// FUNCTION: 0x006A4E00 std::_Uninit_copy<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,std::allocator<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>>
template SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* std::_Uninit_copy(SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, std::allocator<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

