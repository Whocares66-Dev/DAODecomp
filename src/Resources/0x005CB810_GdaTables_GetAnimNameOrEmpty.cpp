#include "GdaTables.h"


// FUNCTION: 0x005CB810
void* GdaTables::GetAnimNameOrEmpty(unsigned int animId)
{
    unsigned char local;
    return GetAnimName(animId, &local);
}
