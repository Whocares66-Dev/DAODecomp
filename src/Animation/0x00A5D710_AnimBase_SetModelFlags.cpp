#include "AnimModelLods.h"
#include "AnimBase.h"

// FUNCTION: 0x00A5D710
void AnimBase::SetModelFlags(unsigned int bits)
{
    modelLods->currentModel->SetFlagBits(bits);
}
