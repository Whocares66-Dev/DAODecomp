#include "ECBase/ECDynArray.h"
namespace Renderer {
class FrameBufferEffect;
}




namespace Renderer {

class FrameBufferEffect {
public:
    void RemoveDependent(FrameBufferEffect* effect);
private:
    int pad0[24];
    ECBase::ECDynArray<FrameBufferEffect*> dependents;
};

}

// FUNCTION: 0x0045F610
void Renderer::FrameBufferEffect::RemoveDependent(FrameBufferEffect* effect)
{
    ECBase::ECDynArray<FrameBufferEffect*>* d = &dependents;
    unsigned int index = 0;
    unsigned int count = d->size();
    bool removed = false;
    do {
        if ((unsigned int)index >= (unsigned int)count) {
            return;
        }
        if ((*d)[index] == effect) {
            removed = true;
            d->RemoveAt(index);
        }
        index = index + 1;
    } while (!removed);
}
