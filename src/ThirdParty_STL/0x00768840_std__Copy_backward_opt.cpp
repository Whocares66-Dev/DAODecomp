#include <vector>
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification { int value; };

struct Observable { virtual ~Observable(); int value; };
template<class T, class L, class S, class N> struct Attribute : IAttribute, Observable, N {
    Attribute& operator=(const Attribute& o) {
        N::value = static_cast<const N*>(&o)->value;
        Observable::value = static_cast<const Observable*>(&o)->value;
        return *this;
    }
};
}
typedef SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
// FUNCTION: 0x00768840 std::_Copy_backward_opt
template Attr* __cdecl std::_Copy_backward_opt(Attr*, Attr*, Attr*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
