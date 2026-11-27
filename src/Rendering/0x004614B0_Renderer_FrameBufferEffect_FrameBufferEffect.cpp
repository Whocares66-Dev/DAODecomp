#include <map>
#include <string>
#include <vector>
#include "ECBase/ECDynArray.h"
#include "Renderer/FrameBufferEffect.h"






// FUNCTION: 0x004614B0
Renderer::FrameBufferEffect::~FrameBufferEffect() {
    UpdateDependencies(6);
    ((ECBase::ECDynArray<void*>*)&stages)->DeleteAll(true);
    ((FrameBufferEffect*)&resources)->DeleteResources();
}
