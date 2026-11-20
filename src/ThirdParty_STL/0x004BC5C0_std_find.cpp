#include <deque>
#include <algorithm>
namespace Multithreading { class Task; }
typedef std::_Deque_iterator<Multithreading::Task*, std::allocator<Multithreading::Task*>, true> It;
template It std::find(It, It, Multithreading::Task* const&);
// FUNCTION: 0x004BC5C0 std::find<std::_Deque_iterator<Multithreading::Task *>,Multithreading::Task *>
