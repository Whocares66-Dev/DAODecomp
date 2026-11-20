#include <algorithm>
#include <string>
template<> std::wstring& std::wstring::operator=(const std::wstring&);
struct AreaBox { float f0, f1, f2; AreaBox& operator=(const AreaBox& o) { f0=o.f0; f1=o.f1; f2=o.f2; return *this; } };
struct AreaNamed { float f0, f1, f2; AreaNamed& operator=(const AreaNamed& o) { f0=o.f0; f1=o.f1; f2=o.f2; return *this; } };
struct AreaEntry {
 AreaBox box; AreaNamed named; std::wstring unk18, unk34;
 AreaEntry& operator=(const AreaEntry& o) { box=o.box; named=o.named; unk18=o.unk18; unk34=o.unk34; return *this; }
};
// FUNCTION: 0x0067BCA0 std::_Copy_opt<AreaEntry*,AreaEntry*>
template AreaEntry* std::_Copy_opt<AreaEntry*, AreaEntry*>(AreaEntry*, AreaEntry*, AreaEntry*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
