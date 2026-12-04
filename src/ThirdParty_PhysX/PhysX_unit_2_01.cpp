#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>
#include <stdlib.h>

namespace NXU
{
const char *EnumToString(NxSphericalJointFlag value);
}

struct GlobalContext
{
    void *data;
    unsigned int count;
    unsigned int capacity;
    __declspec(noinline) void Invoke();
};
GlobalContext DAT_00C3EC3C;

// From src/ThirdParty_PhysX/0x00AD8FB0_FUN_00AD8FB0.cpp
// FUNCTION: 0x00AD8FB0
void FUN_00AD8FB0()
{
    DAT_00C3EC3C.Invoke();
}

void GlobalContext::Invoke()
{
    if (data != 0)
        free(data);
    count = 0;
    capacity = 0;
    data = 0;
}
