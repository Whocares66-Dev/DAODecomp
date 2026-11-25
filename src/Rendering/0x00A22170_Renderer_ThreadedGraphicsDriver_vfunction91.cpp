// Candidate for 0x00A22170 ::Renderer::ThreadedGraphicsDriver::vfunction91.
#include "Graphics/Texture2D.h"

namespace Renderer {

class ThreadedGraphicsDriver {
public:
    void vfunction91(void *texture, void *a2, void *a3, void *a4, void *a5);
};

}

// FUNCTION: 0x00A22170
void ::Renderer::ThreadedGraphicsDriver::vfunction91(void *texture, void *a2, void *a3, void *a4, void *a5)
{
    ((Graphics::TextureInternal *)texture)->LockMutex();
    ((Graphics::Texture2D *)texture)->GetDynamicData((int)a2, (int *)a3, (Graphics::LockedRect *)a4);
}
