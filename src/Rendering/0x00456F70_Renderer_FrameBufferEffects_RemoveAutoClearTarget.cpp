// Candidate for 0x00456F70 Renderer::FrameBufferEffects::RemoveAutoClearTarget. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Core {
public:
    void VectorRemoveValue(void** value);
};

extern Core g_autoClearResources;

namespace Renderer {
namespace FrameBufferEffects {

// FUNCTION: 0x00456F70
void RemoveAutoClearTarget(void* target)
{
    g_autoClearResources.VectorRemoveValue(&target);
}

}
}
