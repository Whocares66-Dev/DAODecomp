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

// FUNCTION: 0x00456400 std::_Median<Renderer::FrameBufferEffect * *>
template void std::_Median<Renderer::FrameBufferEffect**, FrameBufferEffectPred>(
    Renderer::FrameBufferEffect**, Renderer::FrameBufferEffect**, Renderer::FrameBufferEffect**, FrameBufferEffectPred);
