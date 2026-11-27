#include "Fesl/FeslUnknown_00425940.h"
#include "Fesl/Allocator.h"
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator* DAT_00C1D9E0;

// FUNCTION: 0x00425940
void Fesl::FeslUnknown_00425940::FUN_00425940()
{
    char* p = first;
    if (end - p > 1 && p) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0) DAT_00C1D9E0->vf08_Free(p, 0);
        else free(p);
    }
}
