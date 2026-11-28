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

template <> std::deque<Multithreading::Task *>::reference std::deque<Multithreading::Task *>::front();

// FUNCTION: 0x004BC0F0
Multithreading::Task *&Multithreading::TaskPriorityMap::Front()
{
    for (iterator it = begin(); it != end(); ++it)
    {
        if (!it->second.empty())
            return it->second.front();
    }
    return s_nullTask;
}

// FUNCTION: 0x004BC540
Multithreading::Task *Multithreading::TaskPriorityMap::PopFront()
{
    for (iterator it = begin(); it != end(); ++it)
    {
        if (!it->second.empty())
            return it->second.PopFront();
    }
    return s_nullTask;
}
