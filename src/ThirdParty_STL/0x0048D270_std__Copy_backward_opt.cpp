#include <deque>
#include <algorithm>
typedef std::_Deque_iterator<unsigned int, std::allocator<unsigned int>, false> Iter;
// FUNCTION: 0x0048D270 std::_Copy_backward_opt
void* force_it = (void*)(Iter (*)(Iter, Iter, Iter, std::bidirectional_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag)) &std::_Copy_backward_opt<Iter, Iter>;
