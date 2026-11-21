// Candidate for 0x004919D0 LockerManager::WriteChunk.

#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
namespace ECFileAccess {

}

struct Stub {
    static void NoOp(int a, int b);
};

class LockerManager {
public:
    char pad0[0x28f8];
    ECFileAccess::FileAccess* fileAccess28f8;

    bool WriteChunk(void* transfer, int count);
};

// FUNCTION: 0x004919D0
bool LockerManager::WriteChunk(void* transfer, int count)
{
    ECFileAccess::FileAccess* fa = fileAccess28f8;
    if (fa != 0 && fa->handle != (void*)-1) {
        char* t = (char*)transfer;
        unsigned int n = fa->Write(t + *(int*)(t + 0x28c8) * 0x1000 + 0x8c8, count, 1);
        if (n != (unsigned int)count) {
            Stub::NoOp(0, 0xaebeec);
            return false;
        }
        *(int*)(t + 0x28cc) += count;
        return true;
    }
    Stub::NoOp(0, 0xaebec0);
    return false;
}
