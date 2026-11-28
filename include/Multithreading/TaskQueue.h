#pragma once

#include <deque>
#include <map>
#include "Multithreading/Mutex.h"

namespace Multithreading
{
class Task;

class Semaphore
{
  public:
    bool Wait(unsigned int timeout);
    bool Release(long count);
    ~Semaphore();
    void *handle;
};

typedef std::map<unsigned int, std::deque<Task *>, std::greater<unsigned int> > PriorityQueues;

class TaskPriorityMap : public PriorityQueues
{
  public:
    bool IsEmpty();
    Task *PopFront();
    bool Remove(Task *&);
    Task *&Front();
};

class TaskQueue
{
  public:
    TaskQueue();
    ~TaskQueue();
    Mutex mutex;
    Semaphore sem;
    TaskPriorityMap queues;
};
} // namespace Multithreading
