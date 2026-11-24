#include "Animation/AnimationManager.h"


namespace GraphicsStructures {
class Object {
public:
    double GetFrameDelta();
private:
    int pad0[0x260 / 4];
    unsigned int flags;
    int pad1[(0x2E8 - 0x264) / 4];
    double animationSpeed;
};
}

// FUNCTION: 0x005502D0
double GraphicsStructures::Object::GetFrameDelta()
{
    Animation::AnimationManager* mgr = Animation::AnimationManager::Get();
    return mgr->GetFrameDelta(!((flags >> 13) & 1)) * animationSpeed;
}
