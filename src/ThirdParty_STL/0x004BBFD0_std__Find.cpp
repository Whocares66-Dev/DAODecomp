#include <deque>
#include <algorithm>
namespace Multithreading { class Task; }
typedef std::_Deque_iterator<Multithreading::Task*, std::allocator<Multithreading::Task*>, false> Iter;
// FUNCTION: 0x004BBFD0 std::_Find
template Iter std::_Find(Iter, Iter, Multithreading::Task* const&);
