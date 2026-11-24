#include "Graphics/MaterialEffectPass.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/FrameBufferEventGroup.h"

void __cdecl _invalid_parameter_noinfo();

typedef ECBase::ECDynArray<Renderer::FrameBufferStage*> StageArray;

// The vector's size and checked start as the exe's inline code computes them.
__forceinline unsigned StageCount(StageArray& v) { return v.RawFirst() == 0 ? 0 : v.RawLast() - v.RawFirst(); }
__forceinline Renderer::FrameBufferStage** StageData(StageArray& v, unsigned i)
{
    Renderer::FrameBufferStage** begin = v.RawFirst();
    if (begin != 0 && i < StageCount(v)) {
        if (begin > v.RawLast()) _invalid_parameter_noinfo();
        if (begin >= v.RawLast()) _invalid_parameter_noinfo();
        return begin;
    }
    return 0;
}

// FUNCTION: 0x00504AE0
bool Graphics::MaterialEffectPass::Apply(int,int,int,void*,int) {
    unsigned count = StageCount(stages);
    Renderer::FrameBufferStage** base = StageData(stages, 0);
    for (unsigned i = 0; i < count; ++i) reinterpret_cast<Renderer::FrameBufferEventGroup*>(base[i])->RunOwnEvent();
    return true;
}
