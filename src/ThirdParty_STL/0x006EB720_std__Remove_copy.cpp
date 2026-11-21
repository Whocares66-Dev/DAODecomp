#include <vector>
#include <string>
#include <algorithm>
namespace ECBase { class ECString : public std::wstring { public: bool operator==(const ECString&); }; }
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >& basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::operator=(const basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >&); }
typedef std::vector<std::wstring>::iterator Iter;
// FUNCTION: 0x006EB720 std::_Remove_copy
void* force_it = (void*)(Iter(*)(ECBase::ECString*, ECBase::ECString*, Iter, const ECBase::ECString&))&std::_Remove_copy<ECBase::ECString*, Iter, ECBase::ECString>;
