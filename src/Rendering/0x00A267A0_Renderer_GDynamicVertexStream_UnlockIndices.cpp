namespace Graphics {
void* __cdecl GetCurrentDriver();
}

namespace Renderer {
class GDynamicVertexStream {
public:
    char pad0[0x28];
    int unk28;
    void UnlockIndices();
};
}

typedef void (__thiscall *DriverFn)(void* self, int arg);

// FUNCTION: 0x00A267A0
void Renderer::GDynamicVertexStream::UnlockIndices()
{
    void* drv = Graphics::GetCurrentDriver();
    DriverFn fn = (DriverFn)((*(void***)drv)[0x15c / 4]);
    fn(drv, unk28);
}
