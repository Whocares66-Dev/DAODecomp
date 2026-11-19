namespace Graphics {
void* __cdecl GetCurrentDriver();
}

namespace Renderer {
class GDynamicVertexStream {
public:
    char pad0[0x24];
    int unk24;
    void UnlockVertices();
};
}

// FUNCTION: 0x00A26700
void Renderer::GDynamicVertexStream::UnlockVertices()
{
    void* drv = Graphics::GetCurrentDriver();
    typedef void (__thiscall *Fn)(void*, int);
    ((Fn)((*(void***)drv)[0x15c / 4]))(drv, unk24);
}
