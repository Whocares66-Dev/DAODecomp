#include <algorithm>
namespace Renderer { struct FrameBufferEffect { int pad[32]; unsigned priority; }; }
struct FrameBufferEffectPred {
    bool operator()(Renderer::FrameBufferEffect* a, Renderer::FrameBufferEffect* b) const { if (a->priority > b->priority) return false; return true; }
};
// FUNCTION: 0x00457060 std::_Sort
template void std::_Sort(Renderer::FrameBufferEffect**, Renderer::FrameBufferEffect**, int, FrameBufferEffectPred);
