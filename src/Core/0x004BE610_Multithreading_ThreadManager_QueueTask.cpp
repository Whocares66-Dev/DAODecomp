namespace std {
template<class T> struct greater { };
template<class T> struct deque {
    void push_back(const T& v);
};
template<class K, class V, class C> struct map {
    V* operator[](const K& key);
};
}

namespace Multithreading {

class Task {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual int GetCount();
    int unk4;
    Task* unk8;
    unsigned int index;
};

class Mutex {
public:
    char pad0[0x20];
    bool Lock(int timeout);
    bool Unlock();
};

class Semaphore {
public:
    int pad0;
    bool Release(long count);
};

class QueueSlot {
public:
    Mutex mutex;
    Semaphore sem;
    std::map<unsigned int, std::deque<Task*>, std::greater<unsigned int>> queues;
};

class ThreadManager {
public:
    char pad0[0x24];
    QueueSlot* slots[16];
    bool QueueTask(Task* waiter, Task* task);
};

}

class Stub {
public:
    unsigned char flag;
    unsigned int GetDword_0x4_OfArg(const void* arg);
};

// FUNCTION: 0x004BE610
bool Multithreading::ThreadManager::QueueTask(Task* waiter, Task* task)
{
    if (task != 0) {
        task->unk4 = 1;
    }
    Task* arg = waiter;
    arg->unk8 = task;
    QueueSlot* slot = slots[arg->index];
    if (slot == 0) {
        arg->f1();
        return true;
    }
    slot->mutex.Lock(-1);
    Stub s;
    s.flag = 0;
    unsigned int key = s.GetDword_0x4_OfArg(arg);
    std::deque<Task*>* q = slot->queues[key];
    q->push_back(waiter);
    slot->mutex.Unlock();
    int count = arg->GetCount();
    slot->sem.Release(count);
    return true;
}
