namespace Graphics {
class RenderTarget;
}

template<class T> class FixedArray {
public:
    T* data;
    unsigned int count;
    static FixedArray<T> s_default;
};

namespace Multithreading {
class ScopedLock {
public:
    int unk0;
    int unk4;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
}

extern int g_renderTargetMutex;

namespace Renderer {
extern FixedArray<unsigned int> s_boundTargets;
}

namespace Renderer {
namespace FrameBufferEffects {

// FUNCTION: 0x00455F50
void ForgetBoundTarget(void* target)
{
    Multithreading::ScopedLock lock(&g_renderTargetMutex, false);
    unsigned int i = 0;
    void** p = (void**)Renderer::s_boundTargets.data;
    void** base = (void**)Renderer::s_boundTargets.data;
    for (; i < 5; ++i, ++p) {
        void** cur = (void**)&FixedArray<Graphics::RenderTarget*>::s_default;
        if (i < Renderer::s_boundTargets.count) {
            cur = p;
        }
        if (*cur == target) {
            void** out;
            if (i >= Renderer::s_boundTargets.count) {
                out = (void**)&FixedArray<Graphics::RenderTarget*>::s_default;
            } else {
                out = base + i;
            }
            *out = 0;
            return;
        }
    }
}

}
}
