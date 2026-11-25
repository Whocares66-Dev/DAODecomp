#include "AnimModelLods.h"

// FUNCTION: 0x00A5CAD0
void AnimBase::RequestModelLod(int lod, bool keep, bool async)
{
    modelLods->FUN_00A686E0(lod, keep, async);
}
