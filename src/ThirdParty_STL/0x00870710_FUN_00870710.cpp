#include <set>
// Descends the unsigned-key tree, inserts the value, and returns an iterator/success pair.
// FUNCTION: 0x00870710 std::_Tree::insert
template class std::_Tree<std::_Tset_traits<unsigned, std::less<unsigned>, std::allocator<unsigned>, true> >;
