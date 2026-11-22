// Candidate for 0x00A22170 Renderer::ThreadedGraphicsDriver::vfunction91.

// Texture2D.h carries a separate legacy base declaration. Isolate its
// duplicate types so both published headers can be used in this translation unit.
#define Token Texture2DHeaderToken
#define IMemoryFootprint Texture2DHeaderMemoryFootprint
#define TextureInternal Texture2DHeaderTextureInternal
// The address library names this operation GetDynamicData.
#define LockSystemCopy GetDynamicData
#include "Graphics/Texture2D.h"
#undef LockSystemCopy
#undef TextureInternal
#undef IMemoryFootprint
#undef Token
#include "Graphics/TextureInternal.h"

namespace Renderer {

class ThreadedGraphicsDriver {
public:
    void vfunction91(void *texture, void *a2, void *a3, void *a4, void *a5);
};

}

// FUNCTION: 0x00A22170
void Renderer::ThreadedGraphicsDriver::vfunction91(void *texture, void *a2, void *a3, void *a4, void *a5)
{
    ((Graphics::TextureInternal *)texture)->LockMutex();
    ((Graphics::Texture2D *)texture)->GetDynamicData((int)a2, (int *)a3, (int *)a4);
}

