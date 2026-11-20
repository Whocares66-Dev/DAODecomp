// Candidate for 0x00418CE0 FUN_00418CE0. Check: python tools/daocheck.py <this file>

struct GMutex { int pad[7]; ~GMutex() throw(); };
struct GWaitCondition { int pad[4]; ~GWaitCondition() throw(); };

struct Waiter {
    int value;
    GMutex mutex;
    GWaitCondition condition;
    void Run();
    void FUN_0099E960();
};

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

extern Waiter* volatile DAT_00C1D3E4;

// Stops the global Waiter: runs it, destroys its condition and mutex, frees it, and clears the global.
// FUNCTION: 0x00418CE0
void FUN_00418CE0()
{
    void* volatile ptr;
    if (DAT_00C1D3E4 != 0) {
        DAT_00C1D3E4->Run();
        ptr = DAT_00C1D3E4;
        ptr = ptr;
        if (ptr != 0) {
            Waiter* w = (Waiter*)ptr;
            w->condition.~GWaitCondition();
            w->mutex.~GMutex();
            w->FUN_0099E960();
            GMemory::Free(w);
        }
        DAT_00C1D3E4 = 0;
    }
}
