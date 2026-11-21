#include <map>
#include <deque>
#include <functional>
namespace Multithreading { class Task; }
// FUNCTION: 0x004BE470 std::map<unsigned int,std::deque<Multithreading::Task *>,std::greater<unsigned int>>::operator[]
template class std::map<unsigned int, std::deque<Multithreading::Task*>, std::greater<unsigned int> >;
