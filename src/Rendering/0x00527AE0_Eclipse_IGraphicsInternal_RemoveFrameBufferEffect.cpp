namespace Renderer {
class Renderer {
public:
    void RemoveFrameBufferEffect(void* effect);
};
}

#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00527AE0
void Eclipse::IGraphicsInternal::RemoveFrameBufferEffect(void* effect)
{
    GetRenderer()->RemoveFrameBufferEffect(effect);
}
