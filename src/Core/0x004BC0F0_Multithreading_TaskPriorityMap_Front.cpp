
#include <map>
#include <deque>
#include <functional>
namespace Multithreading {
class Task;
class TaskPriorityMap : public std::map<unsigned int, std::deque<Task *>,
                                        std::greater<unsigned int> > {
public:
  static Task *s_nullTask;
  Task *&Front();
};
} // namespace Multithreading
// out of line in the exe: std::deque<unsigned int>::front 0x004A6380, one
// folded body for 4-byte elements
template <>
std::deque<Multithreading::Task *>::reference
std::deque<Multithreading::Task *>::front();

// FUNCTION: 0x004BC0F0
Multithreading::Task *&Multithreading::TaskPriorityMap::Front() {
  for (iterator it = begin(); it != end(); ++it) {
    if (!it->second.empty())
      return it->second.front();
  }
  return s_nullTask;
}
