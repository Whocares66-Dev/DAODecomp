// Candidate for 0x004C4DA0 Multithreading::Task::Task.

#include "Multithreading/Task.h"
class ECMemory {
public:
    static int GetCurrentPoolId();
};

namespace Stub {
int __cdecl ReturnMaxInt();
}



// FUNCTION: 0x004C4DA0
Multithreading::Task::Task(int kind)
{
    unk4 = 100;
    unk8 = 0;
    priority = kind;
    unk10[0] = ECMemory::GetCurrentPoolId();
    unk10[1] = Stub::ReturnMaxInt();
}
