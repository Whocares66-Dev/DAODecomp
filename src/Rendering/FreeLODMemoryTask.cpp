#include "../../include/FreeLODMemoryTask.h"
namespace Stub { int __cdecl ReturnMaxInt(); }

class ECMemory {
public:
    static void FreeSubPool(void* p);
    static int GetCurrentPoolId();
};

// From src/Rendering/0x005D1FC0_FreeLODMemoryTask_Execute.cpp
// FUNCTION: 0x005D1FC0
int FreeLODMemoryTask::Execute(int unused)
{
    ECMemory::FreeSubPool(this->poolA);
    ECMemory::FreeSubPool(this->poolB);
    delete this;
    return 3;
}

FreeLODMemoryTask::FreeLODMemoryTask(unsigned int a, unsigned int b) : Multithreading::Task(7)
{
    poolA = (void*)b;
    poolB = (void*)a;
}




Multithreading::Task::Task(int kind)
{
    unk4 = 100;
    unk8 = 0;
    unkC = kind;
    unk10 = ECMemory::GetCurrentPoolId();
    unk14 = Stub::ReturnMaxInt();
}


