#include <vector>
#include <memory>
typedef std::vector<int> V;
// FUNCTION: 0x00A53AC0 std::_Uninit_move
V* (*force_it)(V*, V*, V*, std::allocator<V>&, std::_Swap_move_tag, std::_Range_checked_iterator_tag) = &std::_Uninit_move<V*, V*, std::allocator<V> >;
