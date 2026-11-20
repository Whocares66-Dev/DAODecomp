#include <map>
#include <utility>

typedef std::pair<const wchar_t*, const wchar_t*> WPair;

// FUNCTION: 0x00A691A0 std::_Tree<std::pair<wchar_t const *,wchar_t const *>>::_Buynode
template class std::_Tree<std::_Tmap_traits<WPair, int,
    std::less<WPair>,
    std::allocator<std::pair<const WPair, int> >, false> >;
