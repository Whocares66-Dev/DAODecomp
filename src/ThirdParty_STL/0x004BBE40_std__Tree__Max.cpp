#include <deque>
#include <map>
#include "Math/VectorUA4f.h"

namespace Multithreading { class Task; }
typedef std::deque<Multithreading::Task*> TaskDeque;

// FUNCTION: 0x004BBE40 std::_Tree::_Max
template class std::_Tree<std::_Tmap_traits<unsigned int, TaskDeque, std::greater<unsigned int>,
    std::allocator<std::pair<const unsigned int, TaskDeque> >, false> >;
