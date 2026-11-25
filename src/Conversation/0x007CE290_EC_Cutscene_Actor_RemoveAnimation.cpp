#include "AnimBase.h"
#include "CCCreature.h"
#include "SEffectsHolder.h"

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

// the cutscene model at Actor+0x154: slot 19 returns its animation target, whose slot 9 removes a clip
// (types not declared yet; only the slots this function calls)
class CutsceneModelAnimation {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(void* treeName, void* clipName);
    virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38();
    virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual void vf48();
    virtual CutsceneModelAnimation* vf4c();
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void RemoveAnimation(ECBase::ECString* treeName, ECBase::ECString* clipName);
    void* GetMappedCreature();

    char pad0[0x154];
    CutsceneModelAnimation* model;
    char pad1[0x1c0 - 0x158];
    unsigned int mappedCreatureId;
    char pad2[0x1e0 - 0x1c4];
    AnimBase* assembledEntity;
};
}
}

// FUNCTION: 0x007CE290
void EC::Cutscene::Actor::RemoveAnimation(ECBase::ECString* treeName, ECBase::ECString* clipName)
{
    if (clipName->size() != 0) {
        if (mappedCreatureId != 0xffffffff) {
            if (g_clientExoApp != 0) {
                CCCreature* creature = (CCCreature*)GetMappedCreature();
                if (creature != 0) {
                    AnimBase* sub = static_cast<SEffectsHolder*>(creature)->GetAnimation();
                    sub->StopAnimation(*clipName, treeName);
                    return;
                }
            }
        }
        else if (model != 0) {
            if (treeName->size() > 4) {
                CutsceneModelAnimation* obj = model->vf4c();
                obj->vf24(treeName, clipName);
            }
        }
        else if (assembledEntity != 0) {
            assembledEntity->StopAnimation(*clipName, treeName);
        }
    }
}
