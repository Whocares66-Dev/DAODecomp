// Candidate for 0x004D7E60 Multithreading::TaskGroup::RemoveFromQueue.

class Stub {
public:
    int GetDword_0x0();
};

namespace Multithreading {

class TaskPriorityMap {
public:
    void* Front();
    void PopFront();
};

class TaskGroup {
public:
    void RunNextTask();
    void RunInline();
    char pad0[0x18];
    unsigned char flag18;
    unsigned char flag19;
    char pad1[2];
    Stub waiter;
    TaskGroup* RemoveFromQueue(void* manager);
};

}

struct TaskManager {
    int pad0[9];                              // up to +0x24
    Multithreading::TaskPriorityMap queue;    // +0x24
};

// FUNCTION: 0x004D7E60
Multithreading::TaskGroup* Multithreading::TaskGroup::RemoveFromQueue(void* manager)
{
    TaskManager* m = (TaskManager*)manager;
    if (waiter.GetDword_0x0() < 0) {
        if (*(Multithreading::TaskGroup**)m->queue.Front() == this) {
            m->queue.PopFront();
            this->flag19 = 1;
        }
    }
    return this;
}
