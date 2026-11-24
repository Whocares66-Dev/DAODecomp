#include "Animation/AnimationManager.h"

namespace Animation {
// A view of the clip: no header yet (only the members these functions read are declared).
class ModelAnimation {
public:
    void Load();
    int pad0[11];
    unsigned char unk2c;
    unsigned char unk2d;
};
}

// FUNCTION: 0x0080FEC0
unsigned char Animation::AnimationManager::IsAdditive(const ECBase::ECString& clipName)
{
    Multithreading::SynchSafePointer<ModelAnimation> local = this->FindAnimation(clipName);
    if (local.target == 0) {
        local = this->LoadAnimation(clipName);
    }
    if (local.target != 0) {
        Animation::ModelAnimation* m = local.Get();
        m->Load();
        return m->unk2d;
    }
    return 0;
}
