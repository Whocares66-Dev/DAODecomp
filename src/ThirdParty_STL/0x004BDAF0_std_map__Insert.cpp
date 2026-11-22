#include <map>
#include <deque>
namespace Multithreading { class Task; }
struct Elem20 { std::deque<Multithreading::Task*> tasks; Elem20() {} Elem20(const Elem20& other) : tasks(other.tasks) {} };
// FUNCTION: 0x004BDAF0 std::_Tree<std::_Tmap_traits<int,Elem20>>::_Insert
template class std::map<int, Elem20>; template class std::_Tree<std::_Tmap_traits<int,Elem20,std::less<int>,std::allocator<std::pair<const int,Elem20> >,false> >;
