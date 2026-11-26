#include "Multithreading/Task.h"

class ECMemory {
public:
    static int GetCurrentPoolId();
};

namespace Stub {
int __cdecl ReturnMaxInt();
}

// From src/Core/0x00401C70_Multithreading_Task_RunInline.cpp
// FUNCTION: 0x00401C70
int Multithreading::Task::RunInline()
{
    return Execute(1000.0f);
}

// From src/Core/0x004C4DA0_Multithreading_Task_Task.cpp
// FUNCTION: 0x004C4DA0
Multithreading::Task::Task(int kind)
{
    unk4 = 100;
    unk8 = 0;
    priority = kind;
    unk10[0] = ECMemory::GetCurrentPoolId();
    unk10[1] = Stub::ReturnMaxInt();
}
