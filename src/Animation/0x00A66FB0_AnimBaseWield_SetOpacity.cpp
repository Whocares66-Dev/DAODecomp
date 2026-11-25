// Candidate for 0x00A66FB0 AnimBaseWield::SetOpacity

#include "AnimModelLods.h"
#include "AnimBase.h"
#include "AnimBaseWield.h"



// FUNCTION: 0x00A66FB0
void AnimBaseWield::SetOpacity(float alpha, bool flag)
{
    for (int i = 0; i < 2; ++i) {
        if (weaponLods[i] != 0 && weaponLods[i]->currentModel != 0) {
            ApplyModelOpacity(weaponLods[i]->currentModel, alpha, flag);
        }
    }
    AnimBase::SetOpacity(alpha, flag);
}
