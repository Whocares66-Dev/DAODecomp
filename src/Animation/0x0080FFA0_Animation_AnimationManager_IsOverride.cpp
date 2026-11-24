#include "Animation/AnimationManager.h"

namespace Animation {
// A view of the clip: no header yet (only the members these functions read are declared).
class ModelAnimation {
public:
    void Load();
    int pad0[0x2c / 4];
    unsigned char unk2C;
};
}

// FUNCTION: 0x0080FFA0
unsigned char Animation::AnimationManager::IsOverride(const ECBase::ECString& clipName)
{
    Multithreading::SynchSafePointer<ModelAnimation> h = this->FindAnimation(clipName);
    if (h.target == 0) {
        h = this->LoadAnimation(clipName);
    }
    if (h.target != 0) {
        Animation::ModelAnimation* m = h.Get();
        m->Load();
        return m->unk2C;
    }
    return 0;
}
