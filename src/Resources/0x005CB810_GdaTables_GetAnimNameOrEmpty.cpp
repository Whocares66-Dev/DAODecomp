#include "GdaTables.h"


// FUNCTION: 0x005CB810
ECBase::ECString* GdaTables::GetAnimNameOrEmpty(unsigned int animId)
{
    unsigned char local;
    return GetAnimName(animId, &local);
}
