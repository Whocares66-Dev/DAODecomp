#include <algorithm>
#include <windows.h>
#include <xstring>
// Declare the out-of-line copy assignment missing from the string specialization.
#pragma push_macro("size_type")
#define size_type size_type; basic_string& operator=(const basic_string&) __pragma(pop_macro("size_type"))
#include "ECBase/ECString.h"


namespace SmartData { struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {}; template<class T,class L,class S,class N> class Attribute; template<> class Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> { public: int unk0; int unk4; int unk8; std::wstring text; }; }
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
namespace std {
template<> void fill<Attr*,Attr>(Attr* first, Attr* last, const Attr& value) {
 for (; first != last; ++first) {
   first->text = *(&value ? &value.text : 0);
   int const* p = (&value ? &value.unk4 : 0);
   first->unk8 = *(int*)((char*)p + 4);
 }
}
}
// FUNCTION: 0x005DF260 std::fill<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>



