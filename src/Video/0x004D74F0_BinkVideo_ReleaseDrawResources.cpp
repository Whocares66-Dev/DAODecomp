// Candidate for 0x004D74F0 BinkVideo::ReleaseDrawResources.

namespace Multithreading {
template <class T>
struct SynchSafePointer {
    void operator=(void* p);
};
}

namespace Graphics {
void* __cdecl GetSubmitDriver();
}

extern Multithreading::SynchSafePointer<int> g_binkNoAlphaPixelShader;
extern Multithreading::SynchSafePointer<int> g_binkAlphaPixelShader;
extern Multithreading::SynchSafePointer<int> g_binkVertexShader;
extern void* g_binkVertexDeclaration;
extern void* g_binkQuadVertexBuffer;

// FUNCTION: 0x004D74F0
void __cdecl BinkVideo_ReleaseDrawResources(void)
{
    g_binkNoAlphaPixelShader.operator=(0);
    g_binkAlphaPixelShader.operator=(0);
    g_binkVertexShader.operator=(0);
    void* drv = Graphics::GetSubmitDriver();
    typedef void (__thiscall *Fn)(void*, void*);
    Fn f1 = (Fn)(*(void***)drv)[0x6c / 4];
    f1(drv, g_binkVertexDeclaration);
    drv = Graphics::GetSubmitDriver();
    Fn f2 = (Fn)(*(void***)drv)[0x5c / 4];
    f2(drv, g_binkQuadVertexBuffer);
}
