#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
namespace ECBase {
typedef std::wstring ECString;
template<class T> class ECDynArray : public std::vector<T> { public: ~ECDynArray(); };
template<class T> ECDynArray<T>::~ECDynArray() {}
}
// FUNCTION: 0x005E3CB0 std::vector<ECBase::ECDynArray<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > >,std::allocator<ECBase::ECDynArray<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > > >::_Tidy
template class std::vector<ECBase::ECDynArray<ECBase::ECString>>;
