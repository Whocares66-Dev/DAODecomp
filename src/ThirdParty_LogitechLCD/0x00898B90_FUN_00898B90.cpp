#include "std/bad_alloc.h"  // verified class header (tools/adopt.py)
// The verified header omits the runtime constructor. This call interface
// supplies its thiscall ABI without redefining std::bad_alloc.
struct BadAllocConstructor {
    void FUN_00401040(int);
};
void* operator_new(unsigned int);
extern int DAT_00B93078;
__declspec(noreturn) void __stdcall _CxxThrowException(void*, void*);
// Allocates storage for four-byte elements, checking for overflow.
// FUNCTION: 0x00898B90
void* __stdcall FUN_00898B90(unsigned int count)
{
    if (count <= 0) count = 0;
    else if (0xffffffffu / count < 4) {
        unsigned int local[3];
        reinterpret_cast<BadAllocConstructor*>(local)->FUN_00401040(0);
        _CxxThrowException(reinterpret_cast<std::bad_alloc*>(local), &DAT_00B93078);
    }
    count *= 4;
    return operator_new(count);
}
