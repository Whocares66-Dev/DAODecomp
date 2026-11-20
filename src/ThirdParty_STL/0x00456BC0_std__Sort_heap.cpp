#include <algorithm>
namespace Renderer { class FrameBufferEffect; }
struct FrameBufferEffectPred {
    int unk0;
    bool operator()(Renderer::FrameBufferEffect* a, Renderer::FrameBufferEffect* b) const { return a < b; }
};
// FUNCTION: 0x00456BC0 std::_Sort_heap<Renderer::FrameBufferEffect * *>
template void std::_Sort_heap<Renderer::FrameBufferEffect**, FrameBufferEffectPred>(Renderer::FrameBufferEffect**, Renderer::FrameBufferEffect**, FrameBufferEffectPred);
