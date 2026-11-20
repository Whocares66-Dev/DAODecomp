#include <utility>
#include <algorithm>
#include <iterator>
namespace std {
struct wstring { int pad[7]; wstring& operator=(const wstring&); };
}
typedef std::pair<std::wstring, std::wstring> Pair;
// FUNCTION: 0x005B4E80 std::_Copy_backward_opt<std::pair<std::wstring,std::wstring>*,std::pair<std::wstring,std::wstring>*>
void* g = (void*)(Pair*(*)(Pair*,Pair*,Pair*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Pair*,Pair*>;
