#include "Multithreading/TaskDeque.h"
#include <algorithm>

// FUNCTION: 0x004BC1E0
Multithreading::Task *Multithreading::TaskDeque::PopFront()
{
    if (empty())
    {
        return s_nullTask;
    }
    Task *&task = front();
    pop_front();
    return task;
}

// FUNCTION: 0x004BC9D0
bool Multithreading::TaskDeque::Remove(Task *&task)
{
    iterator it = std::find(begin(), end(), task);
    if (it != end())
    {
        erase(it);
        return true;
    }
    return false;
}

Multithreading::Task *Multithreading::TaskDeque::s_nullTask;
