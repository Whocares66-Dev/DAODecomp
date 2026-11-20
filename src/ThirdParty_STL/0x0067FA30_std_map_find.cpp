#include <map>
#include <vector>
struct Key {
    unsigned lo, hi;
    bool operator<(const Key& rhs) const { return hi < rhs.hi || (hi == rhs.hi && lo < rhs.lo); }
};
// FUNCTION: 0x0067FA30 std::_Tree<std::_Tmap_traits<Key,std::vector<unsigned int>>>::find
template class std::map<Key, std::vector<unsigned int> >;
template class std::_Tree<std::_Tmap_traits<Key, std::vector<unsigned int>, std::less<Key>, std::allocator<std::pair<const Key, std::vector<unsigned int> > >, false> >;
