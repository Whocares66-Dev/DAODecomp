#include <algorithm>
namespace Renderer { struct FrameBufferEffect { int pad[32]; unsigned priority; }; }
struct FrameBufferEffectPred {
    bool operator()(Renderer::FrameBufferEffect* a, Renderer::FrameBufferEffect* b) const { if (a->priority > b->priority) return false; return true; }
};
// FUNCTION: 0x00456900 std::_Insertion_sort
 template void std::_Insertion_sort(Renderer::FrameBufferEffect**, Renderer::FrameBufferEffect**, FrameBufferEffectPred);

