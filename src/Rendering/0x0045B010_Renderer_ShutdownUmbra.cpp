#include "D3DDriver/D3DGraphicsDriverManager.h"
namespace Umbra {
namespace Library {
void exit();
}
}

class UmbraObject {
public:
    virtual void Release(int flags);
};

namespace Renderer {
extern UmbraObject* g_umbraSubmissionQueue;
void ShutdownUmbra();
}

extern bool g_umbraInitialized;
extern UmbraObject* g_umbraServices;
extern void* g_pUmbraRenderer;

// FUNCTION: 0x0045B010
void Renderer::ShutdownUmbra()
{
    if (g_umbraInitialized != false) {
        g_umbraInitialized = false;
        Umbra::Library::exit();
        Graphics::GraphicsDriver* dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        
        dev->DestroyUmbraRenderer(g_pUmbraRenderer);
        g_pUmbraRenderer = 0;
        if (g_umbraServices != 0) {
            g_umbraServices->Release(1);
        }
        g_umbraServices = 0;
        if (Renderer::g_umbraSubmissionQueue != 0) {
            Renderer::g_umbraSubmissionQueue->Release(1);
        }
        Renderer::g_umbraSubmissionQueue = 0;
    }
}
