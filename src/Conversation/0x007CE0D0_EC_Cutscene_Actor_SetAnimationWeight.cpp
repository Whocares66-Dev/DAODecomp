#include "AnimBase.h"
#include "CCCreature.h"
#include "SEffectsHolder.h"

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

// the cutscene model at Actor+0x154: slot 19 returns its animation target, whose slot 18 sets a clip's weight
// (types not declared yet; only the slots this function calls)
class CutsceneModelAnimation {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24();
    virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38();
    virtual void vf3C(); virtual void vf40(); virtual void vf44();
    virtual void vf48(void* treeName, void* clipName, float weight, float blend);
    virtual CutsceneModelAnimation* vf4c();
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetAnimationWeight(ECBase::ECString* treeName, ECBase::ECString* clipName, float weight);
    void* GetMappedCreature();

    char pad0[0x154];
    CutsceneModelAnimation* model;
    char pad1[0x1C0 - 0x158];
    unsigned int mappedCreatureId;
    char pad2[0x1E0 - 0x1C4];
    AnimBase* assembledEntity;
};
}
}

// FUNCTION: 0x007CE0D0
void EC::Cutscene::Actor::SetAnimationWeight(ECBase::ECString* treeName, ECBase::ECString* clipName, float weight)
{
    if (clipName->size() != 0) {
        if (mappedCreatureId != 0xffffffff) {
            if (g_clientExoApp != 0) {
                CCCreature* mc = (CCCreature*)GetMappedCreature();
                if (mc != 0) {
                    AnimBase* p = static_cast<SEffectsHolder*>(mc)->GetAnimation();
                    p->SetWeight(clipName, weight, -1.0f, treeName);
                    return;
                }
            }
        } else if (model != 0) {
            if (treeName->size() > 4) {
                CutsceneModelAnimation* p = model->vf4c();
                p->vf48(treeName, clipName, weight, -1.0f);
            }
        } else if (assembledEntity != 0) {
            assembledEntity->SetWeight(clipName, weight, -1.0f, treeName);
            return;
        }
    }
}
