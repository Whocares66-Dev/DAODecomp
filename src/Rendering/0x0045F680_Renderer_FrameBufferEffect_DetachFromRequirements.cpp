#include "ECBase/ECDynArray.h"

namespace Renderer {
class FrameBufferEffect {
public:
    void DetachFromRequirements();
    void RemoveDependent(FrameBufferEffect* dependent);
private:
    char pad0[0x70];
    ECBase::ECDynArray<FrameBufferEffect*> requirements;
};
}

// FUNCTION: 0x0045F680
void Renderer::FrameBufferEffect::DetachFromRequirements() {
    unsigned count = requirements.size();

    for (unsigned i = 0; i < count; ) {
        requirements[i]->RemoveDependent(this);
        if (i + 1 < count) {
            ++i;
            continue;
        }
        break;
    }
}
