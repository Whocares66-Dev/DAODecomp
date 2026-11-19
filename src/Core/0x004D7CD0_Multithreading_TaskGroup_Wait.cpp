#include <windows.h>
#undef Yield

class Stub {
public:
    int GetDword_0x0();
};

namespace Multithreading {

void Yield();

class TaskGroup {
public:
    void RunNextTask();
    void Wait();
    char pad0[0x18];
    unsigned char flag18;
    unsigned char flag19;
    char pad1[2];
    Stub waiter;
    char pad2[3];
    Stub unk20;
};

}

DWORD FUN_0041E870();

// FUNCTION: 0x004D7CD0
void Multithreading::TaskGroup::Wait()
{
    do {
        RunNextTask();
    } while (waiter.GetDword_0x0() >= 0);
    if (this->flag18 == 0) {
        do {
            Multithreading::Yield();
        } while (this->flag18 == 0);
    }
    DWORD start = FUN_0041E870();
    int v = unk20.GetDword_0x0();
    while (v > 0 && FUN_0041E870() - start <= 0x3e8) {
        Multithreading::Yield();
        v = unk20.GetDword_0x0();
    }
}
