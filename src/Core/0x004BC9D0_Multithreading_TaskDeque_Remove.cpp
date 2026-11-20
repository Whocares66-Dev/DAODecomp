#include <deque>
#include <algorithm>

namespace Multithreading {
struct Task;

class TaskDeque : public std::deque<Task*> {
public:
    bool Remove(Task*& task);
};
}

// FUNCTION: 0x004BC9D0
bool Multithreading::TaskDeque::Remove(Task*& task)
{
    std::deque<Task*>::iterator it = std::find(begin(), end(), task);
    if (it != end()) {
        erase(it);
        return true;
    }
    return false;
}
