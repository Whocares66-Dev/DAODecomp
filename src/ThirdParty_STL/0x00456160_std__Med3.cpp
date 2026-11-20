// Candidate for 0x00456160 std::_Med3<Renderer::FrameBufferEffect * *>.
// Median-of-three over FrameBufferEffect* elements, ordered by the unsigned key at +0x80.
#include <algorithm>

namespace Renderer {
struct FrameBufferEffect {
    int pad0[0x20];
    unsigned key;   // +0x80
};
}

struct FrameBufferEffectPred {
    bool operator()(Renderer::FrameBufferEffect* a, Renderer::FrameBufferEffect* b) const {
        return a->key <= b->key;
    }
};

// FUNCTION: 0x00456160 std::_Med3<Renderer::FrameBufferEffect * *>
template void std::_Med3<Renderer::FrameBufferEffect**, FrameBufferEffectPred>(
    Renderer::FrameBufferEffect**, Renderer::FrameBufferEffect**, Renderer::FrameBufferEffect**, FrameBufferEffectPred);
