#include "Multithreading/TaskQueue.h"
#include "Multithreading/ThreadManager.h"
#include "Multithreading/Task.h"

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
        TaskQueue *slot = ElementAt(i);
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

template __declspec(noinline) std::deque<Multithreading::Task *>::reference std::deque<Multithreading::Task *>::front();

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

// From src/Core/0x004BCC80_Multithreading_TaskPriorityMap_Remove.cpp
// FUNCTION: 0x004BCC80
bool Multithreading::TaskPriorityMap::Remove(Task *&task)
{
    TaskKeyOf keyOf = {};
    unsigned int key = keyOf(task);
    const_iterator it = find(key);
    if (it != end())
    {
        return const_cast<TaskDeque &>(it->second).Remove(task);
    }
    return false;
}

Multithreading::Task *Multithreading::TaskPriorityMap::s_nullTask;
