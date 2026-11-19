// Candidate for 0x004BD4B0 Multithreading::ThreadManager::RemoveTask.

namespace Multithreading {

struct Task {
    char pad0[0xc];
    int priority;
};

class TaskPriorityMap {
public:
    bool Remove(Task*& task);
};

class Semaphore {
public:
    int unk0;
    bool Wait(unsigned int timeoutMs);
};

class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
    char pad0[0x20];
    Semaphore sem;
    TaskPriorityMap map;
};

class ThreadManager {
public:
    char pad0[0x24];
    Mutex* queues[0x20];
    bool RemoveTask(Task* task);
};

}

// FUNCTION: 0x004BD4B0
bool Multithreading::ThreadManager::RemoveTask(Task* task) {
    Mutex* m = queues[task->priority];
    if (m == 0) {
        return false;
    }
    m->Lock(-1);
    bool removed = m->map.Remove(task);
    if (removed) {
        m->sem.Wait(0);
    }
    m->Unlock();
    return removed;
}
