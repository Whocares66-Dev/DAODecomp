#include <windows.h>
class FUN_004181F0_Class {
public:
    HANDLE unk0; int unk4; volatile int unk8;
    bool FUN_004181F0();
    void FUN_004189B0(int);
    bool FUN_00418A20(int);
};
// Returns true when the handle is not active; otherwise forwards the argument.
// FUNCTION: 0x00418A20
bool FUN_004181F0_Class::FUN_00418A20(int param_1) {
    if (unk8 != 0) {
        if (!FUN_004181F0()) return true;
        int argument = param_1;
        FUN_004189B0((int&)argument);
    }
    return false;
}

