#include <map>
#include <utility>
typedef std::pair<const wchar_t*, const wchar_t*> Value;
typedef std::_Tmap_traits<const wchar_t*, Value, std::less<const wchar_t*>, std::allocator<std::pair<const wchar_t* const, Value>>, false> Traits;
// FUNCTION: 0x00A691F0 std::_Tree<std::pair<wchar_t const *,wchar_t const *>>::_Buynode
template class std::_Tree<Traits>;
