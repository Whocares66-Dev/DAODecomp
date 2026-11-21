#include <vector>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string(const basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >&); }
namespace SmartData {
struct Array18 { int a[18]; }; struct Array9 { int a[9]; };
struct TokenPath { std::wstring text; Array18 unk1C; Array9 unk64; int unk88; TokenPath();
#pragma auto_inline(off)
__forceinline TokenPath(const TokenPath& o) : text(o.text), unk1C(o.unk1C), unk64(o.unk64), unk88(o.unk88) {}
#pragma auto_inline(on)
bool operator==(const TokenPath& o) const { return unk88 == o.unk88; } bool operator<(const TokenPath& o) const { return unk88 < o.unk88; } }; }
namespace std { template<> void vector<SmartData::TokenPath>::_Destroy(SmartData::TokenPath*, SmartData::TokenPath*); }

namespace std { template<> __forceinline void allocator<SmartData::TokenPath>::deallocate(SmartData::TokenPath* p, unsigned int n) { __assume(p != 0); ::operator delete(p); } }
// FUNCTION: 0x005C67A0 std::vector<SmartData::TokenPath>::_Insert_n
template class std::vector<SmartData::TokenPath>;


