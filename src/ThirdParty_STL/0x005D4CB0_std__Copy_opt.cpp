#include <string>
#include <utility>
#include <algorithm>

typedef std::pair<std::wstring,std::wstring> Pair;

// The original calls std::wstring::operator= out of line (0x004C2AB0) for each member, not expanded.
template<> std::wstring& std::wstring::operator=(const std::wstring&);

// FUNCTION: 0x005D4CB0 std::_Copy_opt<std::pair<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > *,std::pair<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > *,std::forward_iterator_tag>
void* g_0 = (void*)(Pair*(*)(Pair*,Pair*,Pair*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<Pair*,Pair*>;
