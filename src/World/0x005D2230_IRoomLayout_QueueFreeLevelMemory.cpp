// Candidate for 0x005D2230 IRoomLayout::QueueFreeLevelMemory.

// Keep the thread header's older Task declaration separate.
#define Task ThreadHeaderTask
#include "Multithreading/ThreadManager.h"  // verified class header (tools/adopt.py)
#undef Task
#include "FreeLODMemoryTask.h"  // verified class header (tools/adopt.py)

inline FreeLODMemoryTask::FreeLODMemoryTask(unsigned int a, unsigned int b)
    : Multithreading::Task(7)
{
    poolA = (void*)b;
    poolB = (void*)a;
}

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
    ((Multithreading::ThreadManager*)Multithreading::ThreadManager::Get())->QueueTask(
        (Multithreading::ThreadHeaderTask*)new FreeLODMemoryTask(a, b), 0);
    visibleBits[level + 4] = 0xffffffff;
    visibleBits[level + 6] = 0xffffffff;
}
