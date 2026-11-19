// Candidate for 0x0045DDB0 Renderer::FBRenderTargetResource::ReleaseTexture.

namespace Graphics {
void* GetSubmitDriver();
}

namespace Renderer {
class FBRenderTargetResource {
public:
    void ReleaseTexture();
    int pad0[0x4C / 4];
    int unk4C;
    int unk50;
    int unk54;
    int pad58[(0x74 - 0x58) / 4];
    unsigned char unk74;
};
}

// FUNCTION: 0x0045DDB0
void Renderer::FBRenderTargetResource::ReleaseTexture()
{
    if (unk54 != 0 && unk74 == 1) {
        void* drv = Graphics::GetSubmitDriver();
        void** vt = *(void***)drv;
        ((void (__thiscall*)(void*, int))vt[0xd8 / 4])(drv, unk54);
    }
    unk54 = 0;
    unk74 = 0;
}
