#include <stdlib.h>
#include "ECMemory/ECMemoryFunctions.h"

struct GlobalContext
{
    void *data;
    unsigned int count;
    unsigned int capacity;
    __declspec(noinline) void Invoke();
};
GlobalContext DAT_00C3EC3C;

void GlobalContext::Invoke()
{
    if (data != 0)
        free(data);
    count = 0;
    capacity = 0;
    data = 0;
}

// From src/ThirdParty_PhysX/0x00AD8FB0_FUN_00AD8FB0.cpp
// FUNCTION: 0x00AD8FB0
void FUN_00AD8FB0()
{
    DAT_00C3EC3C.Invoke();
}

namespace ECMemory
{
}
void *DAT_00C3EC64 = 0;
int DAT_00C3EC58 = 0;

// From src/ThirdParty_PhysX/0x00AD8FE0_FUN_00AD8FE0.cpp
// FUNCTION: 0x00AD8FE0
void FUN_00AD8FE0()
{
    if (DAT_00C3EC64 != &DAT_00C3EC58)
    {
        ECMemory::Free(DAT_00C3EC64);
    }
}
