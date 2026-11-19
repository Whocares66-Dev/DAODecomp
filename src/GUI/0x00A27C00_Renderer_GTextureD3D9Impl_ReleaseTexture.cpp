namespace General {
struct SafePointer {
    void* Assign(void* target);
};
}

namespace Graphics {
void* __cdecl GetSubmitDriver();
}

namespace Renderer {
class GTextureD3D9Impl {
public:
    virtual ~GTextureD3D9Impl();
    char pad4[0x34];
    void* field_0x38;
    int pad3C;
    void* field_0x40;
    void ReleaseTexture();
};
}

// FUNCTION: 0x00A27C00
void Renderer::GTextureD3D9Impl::ReleaseTexture()
{
    if (field_0x40 != 0) {
        if (field_0x38 != 0) {
            ((General::SafePointer*)&field_0x38)->Assign(0);
            field_0x40 = 0;
            return;
        }
        void* drv = Graphics::GetSubmitDriver();
        void** vt = *(void***)drv;
        ((void (__thiscall*)(void*, void*))vt[0xc4 / 4])(drv, field_0x40);
        field_0x40 = 0;
    }
}
