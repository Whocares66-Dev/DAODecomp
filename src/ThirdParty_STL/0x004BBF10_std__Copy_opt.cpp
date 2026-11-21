#include <deque>
#include <algorithm>
namespace Multithreading { class Task; }
typedef std::_Deque_iterator<Multithreading::Task*, std::allocator<Multithreading::Task*>, false> Iter;
// FUNCTION: 0x004BBF10 std::_Copy_opt
template Iter std::_Copy_opt(Iter, Iter, Iter, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
