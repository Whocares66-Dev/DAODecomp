#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferStage.h"

// FUNCTION: 0x0045F820
void Renderer::FrameBufferEffect::Refresh() {
    for (unsigned int i = 0; i < stages.size(); ++i) {
        FrameBufferStage** p = (i < stages.size()) ? stages.RawFirst() + i : &ECBase::ECDynArray<FrameBufferStage*>::s_default;
        (*p)->Refresh();
    }
}
