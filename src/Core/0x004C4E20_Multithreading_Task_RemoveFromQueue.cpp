// Candidate for 0x004C4E20 Multithreading::Task::RemoveFromQueue. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Multithreading {
class TaskPriorityMap {
public:
    void PopFront();
};
}

struct QueueOwner {
    int pad0[9];                              // up to +0x24
    Multithreading::TaskPriorityMap queue;    // +0x24
};

namespace Multithreading {
class Task {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual Task* RemoveFromQueue(QueueOwner* owner);
};
}

// FUNCTION: 0x004C4E20
Multithreading::Task* Multithreading::Task::RemoveFromQueue(QueueOwner* owner)
{
    owner->queue.PopFront();
    return this;
}
