#include <windows.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Multithreading {


class Thread {
public:
    virtual ~Thread();
    virtual unsigned int Run();
    HANDLE unk4;             // +0x04
    char pad8[4];            // +0x08
    std::wstring name;       // +0x0c
    Mutex mutex;             // +0x28
    bool Finish();
    bool Resume();
    bool WaitForExit();
};
}

// FUNCTION: 0x004E6300
Multithreading::Thread::~Thread()
{
    Finish();
    if (unk4 != 0)
        CloseHandle(unk4);
}
