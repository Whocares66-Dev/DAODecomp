// Candidate for 0x00A22170 Renderer::ThreadedGraphicsDriver::vfunction91.

namespace Graphics {

class TextureInternal {
public:
    void LockMutex();
};

class Texture2D : public TextureInternal {
public:
    void GetDynamicData(int level, int *rect, int *lockedRect);
};

}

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
