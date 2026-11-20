#include <map>
#include <vector>
struct Key8 {
    unsigned lo, hi;
    bool operator<(const Key8& other) const { return hi < other.hi || (hi == other.hi && lo < other.lo); }
};
// FUNCTION: 0x0068A6D0 std::_Tree<std::_Tmap_traits<Key8,std::vector<unsigned int> > >::_Copy
template class std::_Tree<std::_Tmap_traits<Key8, std::vector<unsigned int>, std::less<Key8>, std::allocator<std::pair<const Key8, std::vector<unsigned int> > >, false> >;
