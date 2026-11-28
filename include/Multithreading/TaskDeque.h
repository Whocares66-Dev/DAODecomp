#pragma once

#include <deque>

namespace Multithreading
{
class Task;

class TaskDeque : public std::deque<Task *>
{
  public:
    Task *PopFront();
    bool Remove(Task *&task);
    static Task *s_nullTask;
};
} // namespace Multithreading
