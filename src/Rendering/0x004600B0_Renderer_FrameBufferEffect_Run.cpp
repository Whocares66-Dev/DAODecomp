// Candidate for 0x004600B0 Renderer::FrameBufferEffect::Run.

#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/FrameBufferEventGroup.h"
extern unsigned int g_graphicsDetailLevel;

// The exe calls the vector's begin out of line (0x005C91F0, std::vector<?>::begin) and takes the start as a raw pointer.
namespace std {
template<> vector<Renderer::FrameBufferStage*>::iterator vector<Renderer::FrameBufferStage*>::begin();
}
typedef std::vector<Renderer::FrameBufferStage*> StageVector;
__forceinline Renderer::FrameBufferStage** StagesBegin(StageVector& v)
{
    typedef StageVector::iterator (StageVector::*IteratorMethod)();
    typedef Renderer::FrameBufferStage** (StageVector::*PointerMethod)();
    return (v.*reinterpret_cast<PointerMethod>(static_cast<IteratorMethod>(&StageVector::begin)))();
}

// FUNCTION: 0x004600B0
void Renderer::FrameBufferEffect::Run(int event) {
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
            reinterpret_cast<FrameBufferEventGroup*>(items[i])->Run(event);
        }
    }
}
