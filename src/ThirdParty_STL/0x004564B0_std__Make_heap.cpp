// Candidate for 0x004564B0 std::_Make_heap<Renderer::FrameBufferEffect * *,Renderer::FrameBufferEffect *,int>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.
#include <algorithm>

namespace Renderer {
class FrameBufferEffect;
}

// The predicate is passed by value as one 4-byte argument (the library's int); it must be callable.
struct FrameBufferEffectPred {
    int unk0;
    bool operator()(Renderer::FrameBufferEffect* a, Renderer::FrameBufferEffect* b) const { return a < b; }
};

// FUNCTION: 0x004564B0 std::_Make_heap<Renderer::FrameBufferEffect * *,Renderer::FrameBufferEffect *,int>
template void std::_Make_heap(Renderer::FrameBufferEffect**, Renderer::FrameBufferEffect**, FrameBufferEffectPred, int*, Renderer::FrameBufferEffect**);
