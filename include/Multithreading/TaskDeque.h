#pragma once

#include <deque>

namespace Multithreading
{
class Task;

class TaskDeque : public std::deque<Task *>
{
  public:
    // Out of line (0x004A6380, one body with the packet queue's deque front): TaskPriorityMap::Front 0x004BC0F0
    // jumps to it from its loop, PopFront 0x004BC1E0 calls it.
    Task *&front();
    Task *PopFront();
    bool Remove(Task *&task);
    static Task *s_nullTask;
};
} // namespace Multithreading
