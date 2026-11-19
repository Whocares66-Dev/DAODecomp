// Candidate for 0x00A21800 Renderer::ScaleformRenderer::ReleaseShaders.

namespace Multithreading {
class SynchSafePointer {
public:
    void operator=(void* p);
};
}

namespace Renderer {

class ScaleformRenderer {
public:
    int pad0[0x40 / 4];
    Multithreading::SynchSafePointer* ptrA;

    void ReleaseShaders();
};

}

// FUNCTION: 0x00A21800
void Renderer::ScaleformRenderer::ReleaseShaders()
{
    char* p = (char*)this + 0x108;
    int n = 5;
    do {
        ((Multithreading::SynchSafePointer*)p)->operator=(0);
        p += 0x20;
        n = n - 1;
    } while (n != 0);

    p = (char*)this + 0x40;
    n = 7;
    do {
        ((Multithreading::SynchSafePointer*)p)->operator=(0);
        p += 0x1c;
        n = n - 1;
    } while (n != 0);
}
