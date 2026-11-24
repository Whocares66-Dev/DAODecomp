#include "ECBase/ECDynArray.h"
namespace Renderer {

class FrameBufferEffect;

}


namespace Renderer {

class FrameBufferEffect {
public:
    void SetEnabled(bool enabled);
    void UpdateDependencies(unsigned int flags);
    void EnableDependencies();
private:
    char pad0[4];
    unsigned char enabled;
    char pad1[0x70 - 5];
    ECBase::ECDynArray<FrameBufferEffect*> requirements;
};

}

// FUNCTION: 0x0045F310
void Renderer::FrameBufferEffect::EnableDependencies() {
    unsigned int count = requirements.size();
    for (unsigned i = 0; i < count; ++i) {
        FrameBufferEffect* effect = requirements[i];
        if (!effect->enabled) {
            effect->SetEnabled(true);
            effect->UpdateDependencies(1);
        }
    }
}
