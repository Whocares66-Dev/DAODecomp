#include <map>
#include <deque>
namespace Multithreading { class Task; }
// FUNCTION: 0x004BDED0 std::_Tree<std::_Tmap_traits<unsigned int,std::deque<Multithreading::Task *>,std::greater<unsigned int>>>::insert
template class std::map<unsigned int, std::deque<Multithreading::Task*>, std::greater<unsigned int> >;
template class std::_Tree<std::_Tmap_traits<unsigned int, std::deque<Multithreading::Task*>, std::greater<unsigned int>, std::allocator<std::pair<const unsigned int, std::deque<Multithreading::Task*> > >, false> >;
