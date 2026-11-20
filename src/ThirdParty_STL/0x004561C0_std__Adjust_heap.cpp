#include <algorithm>
namespace Renderer { struct FrameBufferEffect { int pad[32]; unsigned priority; }; }
struct FrameBufferEffectPred {
    bool operator()(Renderer::FrameBufferEffect* a, Renderer::FrameBufferEffect* b) const { return a->priority <= b->priority; }
};
// FUNCTION: 0x004561C0 std::_Adjust_heap
template void std::_Adjust_heap(Renderer::FrameBufferEffect**, int, int, Renderer::FrameBufferEffect*, FrameBufferEffectPred);
