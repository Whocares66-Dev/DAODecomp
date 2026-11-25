#include "AnimBase.h"

// FUNCTION: 0x00A60B30
void AnimBase::AddLodModelName(void* name, unsigned int level)
{
    // 0x0054B380 (unnamed upstream) is ECDynArray<ECString>::FindOrAppend: VectorIndexOf, else the count and push_back
    lodModelNames[level].FindOrAppend(*(const ECBase::ECString*)name);
}
