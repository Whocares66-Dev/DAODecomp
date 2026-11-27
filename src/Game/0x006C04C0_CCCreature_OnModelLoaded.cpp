// Candidate for 0x006C04C0 CCCreature::OnModelLoaded.
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CAppearance.h"
#include "AnimBase.h"

// FUNCTION: 0x006C04C0
void CCCreature::OnModelLoaded(int mode)
{
    AnimBase* anim = GetAnimation();
    if (mode == 0) {
        if (anim != 0) {
            anim->SetPosition(&position);
            anim->SetFacingFromDirection((Vector3*)&orientation, false);
            if (unk7BC != 0) {
                CAppearance::SetupHeadParts(unk7BC, anim);
                BuildModel(unk7BC, pendingModelUpdate, pendingModelRebuild, pendingModelPreserve);
                if (unk7BC != 0) {
                    delete unk7BC;
                    unk7BC = 0;
                }
                CreateMeleeRings();
                SetActive(IsActive());
                CCCreatureStats* st = stats.Get();
                if (st != 0) {
                    unsigned int count = st->activeModalAbilities.Count();
                    for (unsigned int i = 0; i < count; ++i) {
                        st->SetAbilityGuiAttribute(*st->activeModalAbilities.GetOrDefault(i), 1);
                    }
                }
                RecheckWeaponsDrawn(true, false);
                SetIsStatue(isStatue);
            }
        }
    } else if (mode == 1) {
        if (GetModelLodLevel() < 2 && appearance != 0 && appearance->field0x128 != 0) {
            ECBase::ECString headPart;
            appearance->HeadPartName(&headPart, 1);
            AnimBase* anim2 = GetAnimation();
            if (anim2 != 0) {
                anim2->AddModelByName(&headPart, (int)&appearance->tintBlock);
            }
        }
        syncAlign.RefreshWithPartner();
        handItemStealthDirty = 1;
    }
    ApplyFade(true);
}
