namespace std {
template<class T> struct deque {
 int pad[4]; unsigned size;
 bool empty() const { return size == 0; }
 T& front();
};
}
#include "std/_Tree/const_iterator.h"
namespace Multithreading {
class Task;
class TaskPriorityMap : public std::map<unsigned int, std::deque<Task*>, std::greater<unsigned int> > {
public:
 static Task* s_nullTask;
 Task*& Front();
};
}
// FUNCTION: 0x004BC0F0
Multithreading::Task*& Multithreading::TaskPriorityMap::Front() {
 for (iterator it=begin(); it!=end(); ++it) {
  if (!it->second.empty()) return it->second.front();
 }
 return s_nullTask;
}
