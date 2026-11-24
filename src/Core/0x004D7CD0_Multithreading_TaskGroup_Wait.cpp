#include <windows.h>
#undef Yield
#include "Multithreading/TaskGroup.h"

namespace Multithreading {
void Yield();
}

DWORD FUN_0041E870();

// FUNCTION: 0x004D7CD0
void Multithreading::TaskGroup::Wait()
{
    do {
        RunNextTask();
    } while (unk1C.Get() >= 0);
    if (this->unk18 == 0) {
        do {
            Multithreading::Yield();
        } while (this->unk18 == 0);
    }
    DWORD start = FUN_0041E870();
    int v = unk20.Get();
    while (v > 0 && FUN_0041E870() - start <= 0x3e8) {
        Multithreading::Yield();
        v = unk20.Get();
    }
}
