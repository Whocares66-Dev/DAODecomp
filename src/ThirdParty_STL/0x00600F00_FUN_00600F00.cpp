#include <set>
// Inserts an integer into the tree using a position hint.
// FUNCTION: 0x00600F00 std::_Tree<std::_Tset_traits<int>>::insert
template class std::set<int>;
template class std::_Tree<std::_Tset_traits<int,std::less<int>,std::allocator<int>,false> >;
