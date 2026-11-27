#include "Fesl/FeslUnknown_0042A320.h"
#include "Fesl/Allocator.h"
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator* DAT_00C1D9E0;

// FUNCTION: 0x0042A320
int* Fesl::FeslUnknown_0042A320::FUN_0042A320(int count)
{
    if (count != 0) {
        unsigned int size = count * sizeof(int);
        if (DAT_00C1D9E0 == 0) {
            printf("no FESL allocator defined\n");
        }
        if (DAT_00C1D9E0 != 0)
            return static_cast<int*>(DAT_00C1D9E0->vf07_Allocate(size, 0));
        return static_cast<int*>(malloc(size));
    }
    return 0;
}
