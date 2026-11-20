#include <map>
#include <deque>
namespace Multithreading { class Task; }
typedef std::deque<Multithreading::Task*> TaskDeque;
// FUNCTION: 0x004BC170 std::_Tree::find
template class std::_Tree<std::_Tmap_traits<unsigned int, TaskDeque, std::greater<unsigned int>, std::allocator<std::pair<const unsigned int, TaskDeque> >, false> >;
