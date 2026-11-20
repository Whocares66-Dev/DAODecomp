#include <algorithm>
struct TlkString {};
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class A, class B, class C, class D> struct Attribute { int data[13]; };
}
typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Element;
template<> Element* __cdecl std::_Copy_backward_opt<Element*, Element*, std::forward_iterator_tag>(Element*, Element*, Element*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
// FUNCTION: 0x006EE800 std::_Copy_backward_opt
template Element* __cdecl std::_Copy_backward_opt(Element*, Element*, Element*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
