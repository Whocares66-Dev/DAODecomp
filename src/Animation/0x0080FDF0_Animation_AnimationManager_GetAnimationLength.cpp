#include "Animation/AnimationManager.h"

namespace Animation {
// A view of the clip: no header yet (only the members these functions read are declared).
class ModelAnimation {
public:
    void Load();
    int pad0[2];
    float duration;
};
}

// FUNCTION: 0x0080FDF0
float Animation::AnimationManager::GetAnimationLength(const ECBase::ECString& name)
{
    float result = -1.0f;
    Multithreading::SynchSafePointer<ModelAnimation> h = FindAnimation(name);
    if (h.target == 0) {
        h = LoadAnimation(name);
    }
    if (h.target != 0) {
        Animation::ModelAnimation* m = h.Get();
        m->Load();
        result = m->duration;
    }
    return result;
}
