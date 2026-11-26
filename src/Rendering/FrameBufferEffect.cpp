#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferStage.h"

extern unsigned int g_graphicsDetailLevel;

// The exe calls the vector's begin out of line (0x005C91F0, std::vector<?>::begin) and takes the start as a raw
// pointer.
namespace std
{
template <> vector<Renderer::FrameBufferStage*>::iterator vector<Renderer::FrameBufferStage*>::begin();
}
typedef std::vector<Renderer::FrameBufferStage*> StageVector;
__forceinline Renderer::FrameBufferStage** StagesBegin(StageVector& v)
{
    typedef StageVector::iterator (StageVector::*IteratorMethod)();
    typedef Renderer::FrameBufferStage** (StageVector::*PointerMethod)();
    return (v.*reinterpret_cast<PointerMethod>(static_cast<IteratorMethod>(&StageVector::begin)))();
}

// From src/Rendering/0x0045F820_Renderer_FrameBufferEffect_Refresh.cpp
// FUNCTION: 0x0045F820
void Renderer::FrameBufferEffect::Refresh()
{
    for (unsigned int i = 0; i < stages.size(); ++i) {
        FrameBufferStage** p
            = (i < stages.size()) ? stages.RawFirst() + i : &ECBase::ECDynArray<FrameBufferStage*>::s_default;
        (*p)->Refresh();
    }
}

// From src/Rendering/0x004600B0_Renderer_FrameBufferEffect_Run.cpp
// FUNCTION: 0x004600B0
void Renderer::FrameBufferEffect::Run(int event)
{
    if (enabled != 0 && minLod <= (int)g_graphicsDetailLevel) {
        BroadcastEvent(event);
        ECBase::ECDynArray<FrameBufferStage*>* v = &stages;
        FrameBufferStage** items = StagesBegin(*v);
        FrameBufferStage** first = v->RawFirst();
        int count;
        if (first == 0) {
            count = 0;
        } else {
            count = ((int)v->RawLast() - (int)first) >> 2;
        }
        for (int i = 0; i < count; ++i) {
            items[i]->Run(event);
        }
    }
}
