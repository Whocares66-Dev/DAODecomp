#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wstring& o);
    ~wstring();
};
}

namespace Multithreading {
class Mutex {
public:
    int pad[8];
    Mutex(bool recursive, int unused);
    ~Mutex();
};

class Thread {
public:
    virtual ~Thread();
    virtual unsigned int Run();
    HANDLE unk4;
    DWORD unk8;
    std::wstring name;       // +0x0c
    Mutex mutex;             // +0x28
    void* unk48;
    unsigned int unk4C;
    bool unk50;
    bool unk51;
    bool unk52;
    bool unk53;
    bool unk54;
    static unsigned int __stdcall ThreadProc(void* thread);
    Thread(unsigned int mask, const std::wstring& n, bool a, bool b, bool suspended);
};
}

// FUNCTION: 0x004E6190
Multithreading::Thread::Thread(unsigned int mask, const std::wstring& n, bool a, bool b, bool suspended)
    : name(n), mutex(true, 0)
{
    unk4C = mask;
    unk50 = false;
    unk51 = false;
    unk52 = a;
    unk53 = b;
    unk54 = false;
    unk48 = this;
    unk8 = 0;
    unk4 = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)ThreadProc, this,
                        ((suspended == 1 ? 0 : -4) + 4), &unk8);
}
