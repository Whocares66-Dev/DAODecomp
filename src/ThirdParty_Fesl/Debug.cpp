// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Allocator.h"
#include "Fesl/Debug.h"
#include <new>
#include <stdio.h>
#include <windows.h>

extern Fesl::Allocator* DAT_00C1D9E0;
extern Fesl::Debug* DAT_00C1D9E8;

// FUNCTION: 0x00427580
void Fesl::Debug::Init()
{
    if (!DAT_00C1D9E8) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0) {
            Debug* p = (Debug*)DAT_00C1D9E0->vf07_Allocate(0x40, 0);
            if (p) DAT_00C1D9E8 = new (p) Debug;
            else DAT_00C1D9E8 = 0;
        } else {
            OutputDebugStringA("Cannot call Fesl::Debug::Init without first calling Fesl::Allocator::Init\n");
        }
    }
}

// FUNCTION: 0x0042C2D0
void FUN_0042C2D0() {
    Fesl::Debug::Init();
}
