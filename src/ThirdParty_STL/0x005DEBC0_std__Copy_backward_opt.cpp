#include <string>
#pragma inline_depth(1)
#define inline __forceinline
#include <xutility>
#undef inline

template<> std::wstring& std::wstring::operator=(const std::wstring&);
namespace ECBase { class ECString { public: int pad[10]; }; }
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
template<> std::wstring& std::wstring::operator=(const std::wstring&);

// FUNCTION: 0x005DEBC0 std::_Copy_backward_opt
template SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* __cdecl std::_Copy_backward_opt(SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

