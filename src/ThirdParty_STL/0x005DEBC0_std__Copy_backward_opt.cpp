#include <windows.h>
#include <xstring>
#include <xlocale>
namespace std { template<> const ctype<wchar_t>& use_facet<ctype<wchar_t> >(const locale&); }
#include <string>
#include <sstream>
#include <memory>
#include <vector>
// Declare the standard out-of-line assignment used by this copy loop.
#define replace(a,b,c) operator=(const basic_string&); basic_string& replace(a,b,c)
#include "ECBase/ECString.h"
#undef replace
#pragma inline_depth(1)
#define inline __forceinline
#include <xutility>
#undef inline



namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int unk0[3];
    std::wstring value;
    Attribute& operator=(const Attribute& o) { const Attribute* p = &o; value = *(p ? &p->value : 0); const int* q = p ? &p->unk0[1] : 0; unk0[2] = q[1]; return *this; }
};
}


// FUNCTION: 0x005DEBC0 std::_Copy_backward_opt
template SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* __cdecl std::_Copy_backward_opt(SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

