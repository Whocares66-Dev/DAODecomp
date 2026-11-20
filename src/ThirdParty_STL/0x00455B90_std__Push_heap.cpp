#include <algorithm>
namespace Renderer { struct FrameBufferEffect { int pad[32]; unsigned priority; }; }
struct FrameBufferEffectPred {
    bool operator()(Renderer::FrameBufferEffect* a, Renderer::FrameBufferEffect* b) const { return a->priority <= b->priority; }
};
// FUNCTION: 0x00455B90 std::_Push_heap
template void std::_Push_heap(Renderer::FrameBufferEffect**, int, int, Renderer::FrameBufferEffect*, FrameBufferEffectPred);
