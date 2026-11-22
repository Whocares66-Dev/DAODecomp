#include "std/_Tree/const_iterator.h"
#include <deque>
namespace Multithreading {
class Task;
class TaskPriorityMap : public std::map<unsigned int, std::deque<Task*>, std::greater<unsigned int> > {
public:
 bool IsEmpty();
};
}
// FUNCTION: 0x004BC080
bool Multithreading::TaskPriorityMap::IsEmpty() {
 const_iterator it(_Lmost(), this);
 while (true) {
  if (it != end()) {
   if (it->second.empty()) ++it;
   else return false;
  } else return true;
 }
}

