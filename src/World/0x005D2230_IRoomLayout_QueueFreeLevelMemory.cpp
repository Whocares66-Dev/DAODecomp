// Candidate for 0x005D2230 IRoomLayout::QueueFreeLevelMemory.

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    char pad0[0x14];
};
class ThreadManager {
public:
    static ThreadManager* __cdecl Get();
    bool QueueTask(Task* waiter, void* task);
};
}

class FreeLODMemoryTask : public Multithreading::Task {
public:
    FreeLODMemoryTask(unsigned int a, unsigned int b) : Multithreading::Task(7) {
        unk18 = b;
        unk1C = a;
    }
    virtual ~FreeLODMemoryTask();
    unsigned int unk18;
    unsigned int unk1C;
};

class IRoomLayout {
public:
    char pad0[0x288];
    unsigned int visibleBits[16];
    void QueueFreeLevelMemory(int level);
};

// FUNCTION: 0x005D2230
void IRoomLayout::QueueFreeLevelMemory(int level)
{
    unsigned int b = visibleBits[level + 4];
    unsigned int a = visibleBits[level + 6];
    Multithreading::ThreadManager::Get()->QueueTask(new FreeLODMemoryTask(a, b), 0);
    visibleBits[level + 4] = 0xffffffff;
    visibleBits[level + 6] = 0xffffffff;
}
