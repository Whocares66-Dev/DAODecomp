#include <algorithm>
namespace SmartData { struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {}; template<class T,class A,class B,class C> struct Attribute { int d[4]; }; }
typedef SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
namespace std { template<> Attr* _Copy_opt<Attr*,Attr*,forward_iterator_tag>(Attr*,Attr*,Attr*,forward_iterator_tag,_Nonscalar_ptr_iterator_tag,_Range_checked_iterator_tag); }
// FUNCTION: 0x006AF3E0 std::_Copy_opt<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>
template Attr* std::_Copy_opt<Attr*,Attr*>(Attr*,Attr*,Attr*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag);
