#include <algorithm>
namespace std { struct wstring { int pad[7]; wstring& operator=(const wstring*); }; }
namespace ECBase { struct ECString { int v; }; }
namespace SmartData { struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {}; template<class T,class L,class S,class N> class Attribute; template<> class Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification> { public: int unk0; int unk4; int unk8; std::wstring text; }; }
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
namespace std {
template<> void fill<Attr*,Attr>(Attr* first, Attr* last, const Attr& value) {
 for (; first != last; ++first) {
   first->text = (&value ? &value.text : 0);
   int const* p = (&value ? &value.unk4 : 0);
   first->unk8 = *(int*)((char*)p + 4);
 }
}
}
// FUNCTION: 0x005DF260 std::fill<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>



