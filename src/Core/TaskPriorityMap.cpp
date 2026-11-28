#include "Multithreading/TaskQueue.h"
#include "Multithreading/ThreadManager.h"

// FUNCTION: 0x004BC080
bool Multithreading::TaskPriorityMap::IsEmpty()
{
    const PriorityQueues &queues = *this;
    const_iterator it = queues.begin();
    while (true)
    {
        if (it != end())
        {
            if (it->second.empty())
                ++it;
            else
                return false;
        }
        else
        {
            return true;
        }
    }
}

// FUNCTION: 0x004BE350
void Multithreading::TaskQueueVector::DeleteAll(bool erase)
{
    unsigned int count = (unsigned int)size();
    for (unsigned int i = 0; i < count; ++i)
    {
        TaskQueue *slot = (*this)[i];
        delete slot;
    }
    if (erase)
    {
        clear();
        std::vector<TaskQueue *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}
