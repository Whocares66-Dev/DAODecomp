#include <windows.h>

class FUN_004181F0_Class {
public:
    HANDLE unk0;
    int unk4;
    int unk8;
    bool FUN_004181F0();
};

// Polls the handle and increments the counter when it is signaled.
// FUNCTION: 0x004181F0
bool FUN_004181F0_Class::FUN_004181F0() {
    if (WaitForSingleObject(unk0, 0) != 0)
        return false;
    ++unk8;
    return true;
}
