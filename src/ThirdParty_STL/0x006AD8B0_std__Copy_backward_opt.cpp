#include <algorithm>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> struct Attribute {
 struct Storage { int pad; int a; }; int pad; Storage storage; T b;
 Attribute& operator=(const Attribute& o) { b = *(&o ? &o.b : 0); storage.a = (&o ? &o.storage : 0)->a; return *this; }
};
}
typedef SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
// FUNCTION: 0x006AD8B0 std::_Copy_backward_opt
template Attr* std::_Copy_backward_opt(Attr*, Attr*, Attr*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

