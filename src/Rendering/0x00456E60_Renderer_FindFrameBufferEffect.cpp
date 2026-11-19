// Candidate for 0x00456E60 Renderer::FindFrameBufferEffect. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {

class FrameBufferEffects {
public:
    void* Find(void* name);
};

}

extern Renderer::FrameBufferEffects g_loadedFrameBufferEffects;

namespace Renderer {

// FUNCTION: 0x00456E60
void* __cdecl FindFrameBufferEffect(void* name)
{
    return g_loadedFrameBufferEffects.Find(name);
}

}
