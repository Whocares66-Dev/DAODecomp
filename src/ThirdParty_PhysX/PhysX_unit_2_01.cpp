#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

namespace NXU
{
const char *EnumToString(NxSphericalJointFlag value);
}

struct GlobalContext
{
    void Invoke();
};
extern GlobalContext DAT_00C3EC3C;

// From src/ThirdParty_PhysX/0x00AD8FB0_FUN_00AD8FB0.cpp
// FUNCTION: 0x00AD8FB0
void FUN_00AD8FB0()
{
    DAT_00C3EC3C.Invoke();
}
