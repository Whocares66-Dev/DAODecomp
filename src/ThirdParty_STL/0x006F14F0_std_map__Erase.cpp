#include <string>
#include <vector>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); template<> vector<wstring>::~vector(); }
#include <map>
namespace ECBase {
struct ECString { std::wstring value; bool operator<(const ECString& other) const { return value < other.value; } };
template<class T> struct ECDynArray { std::vector<std::wstring> value; };
}
// FUNCTION: 0x006F14F0 std::_Tree<std::_Tmap_traits<ECBase::ECString,ECBase::ECDynArray<ECBase::ECString>>>::_Erase
template class std::map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >;
template class std::_Tree<std::_Tmap_traits<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString>, std::less<ECBase::ECString>, std::allocator<std::pair<const ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > >, false> >;

