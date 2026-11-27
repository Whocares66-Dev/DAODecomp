#include "Multithreading/TaskQueue.h"

// FUNCTION: 0x004BC080
bool Multithreading::TaskPriorityMap::IsEmpty()
{
    const PriorityQueues& queues = *this;
    const_iterator it = queues.begin();
    while (true) {
        if (it != end()) {
            if (it->second.empty())
                ++it;
            else
                return false;
        } else {
            return true;
        }
    }
}
