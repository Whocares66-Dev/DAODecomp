#include <algorithm>
namespace Renderer {
struct FrameBufferEffect { int pad0[0x20]; unsigned key; };
}
struct FrameBufferEffectPred {
    bool operator()(Renderer::FrameBufferEffect* a, Renderer::FrameBufferEffect* b) const { return a->key <= b->key; }
};
// FUNCTION: 0x00456780 std::_Unguarded_partition<Renderer::FrameBufferEffect * *>
template std::pair<Renderer::FrameBufferEffect**, Renderer::FrameBufferEffect**> std::_Unguarded_partition(Renderer::FrameBufferEffect**, Renderer::FrameBufferEffect**, FrameBufferEffectPred);
