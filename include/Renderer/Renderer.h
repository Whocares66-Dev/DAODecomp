#pragma once
// Renderer::Renderer: the frame renderer (one per window or texture target).
// vftable 0x00AE7564 (17 slots), size 0x80 (operator new 0x80 in
// CreateForTexture 0x0045AE70). Constructors: 0x0045A7E0 (window), 0x0045A9F0
// (texture), 0x0045AB20 (device); destructor 0x0045AC70. Slots 9, 10, 11 and 13
// are folded stubs shared with other classes.
#include "Multithreading/Mutex.h" // first: orders intrin.h before windows.h
#include <stddef.h>
#include <vector>
#include "Multithreading/SynchSafePointer.h"
#include "Renderer/ClearColor.h"
#include "Renderer/ShaderParameterList.h"
#include "Renderer/FrameBufferEffects.h"
namespace ECFileAccess { class ImageTextInfo; }
namespace Graphics { class MemoryFootprintTally; }
namespace Graphics { class ICamera; }

struct HWND__;
namespace D3DDriver
{
class D3DGraphicsDriverManager;
}
namespace Graphics
{
class GraphicsDriver;
class MaterialObjectInstance;
class RenderTarget;
class SwapChain;
class Texture;
} // namespace Graphics
namespace GraphicsStructures
{
class Font;
}

namespace Renderer
{
class ShaderParameter;
class MoviePlayerInternal; // Renderer::MoviePlayerInternal (the constructor
                           // 0x0045A7E0 news one at 0x0045A972)

class Renderer
{
  public:
    Renderer(Graphics::GraphicsDriver *dev, HWND__ * a2, int a3, int a4, unsigned char a5, unsigned char a6,
             unsigned char a7, unsigned char a8, bool a9); // 0x0045A7E0
    Renderer(Graphics::GraphicsDriver *dev,
             Multithreading::SynchSafePointer<Graphics::Texture> target); // 0x0045A9F0 (Renderer_Texture)
    Renderer(Graphics::GraphicsDriver *dev);                                     // 0x0045AB20 (Renderer_Device)

    virtual void ApplyCamera(Graphics::ICamera *camera, void *viewState); // slot 0, 0x004597D0
    virtual bool IsValid();                                  // slot 1, 0x0045A9C0
    virtual void vf08(int);                                  // slot 2 (Stub::NoOp_4)
    virtual void RenderMovieFrame();                         // slot 3, 0x00459B90
    virtual void ResetDisplay();                             // slot 4, 0x004594D0
    virtual bool AttachWindow(HWND__ *hwnd, int *width, int *height,
                              bool flag); // slot 5, 0x00459570
    virtual void PresentSurfaceRect(int a, int b, int c, int d,
                                    HWND__ *e);            // slot 6, 0x00459460
    virtual void PresentSurface();                         // slot 7, 0x00459440
    virtual void RecoverDevice();                          // slot 8, 0x00459400
    virtual Graphics::GraphicsDriver *GetGraphicsDriver(); // slot 9 (GetDword_0x8)
    virtual Graphics::RenderTarget *GetRenderTarget();     // slot 10 (GetDword_0x10)
    virtual Graphics::SwapChain *GetSwapChain();           // slot 11, 0x0053CC40 (folded getter of +0xC)
    virtual Multithreading::SynchSafePointer<Graphics::Texture> *GetTargetTexture(Multithreading::SynchSafePointer<Graphics::Texture> *out);             // slot 12, 0x0045AD90
    virtual MoviePlayerInternal *GetMoviePlayer();         // slot 13, 0x00870880 (folded getter of +0x78)
    virtual bool IsFullScreen();                           // slot 14, 0x0045A9D0
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *arg);        // slot 15, 0x00459860
    virtual ~Renderer();                                   // slot 16, 0x0045AC70 (deleting 0x0045AFC0)

    static void __cdecl CreateMainRenderTarget(unsigned int size); // 0x004569F0
    void AddFrameBufferEffect(FrameBufferEffect *effect);                       // 0x00459610
    void RemoveFrameBufferEffect(FrameBufferEffect *effect);                    // 0x00459620
    void BeginRender(Graphics::ICamera *camera);                                // 0x00459B00
    void Clear();                                                  // 0x004598A0
    static void Destroy(void *obj);                                // 0x004593D0
    void DrawPhysicsDebug();                                       // 0x00459630
    void EndRender(Graphics::ICamera *camera);                                  // 0x004598F0
    void QueueScreenshot(const ShaderParameter &param);            // 0x0045A4F0
    void SaveQueuedScreenshots();                                  // 0x0045A500
    void SetClearColor(const ClearColor &rgba);                    // 0x004597B0
    void SetClearFlags(unsigned int *flags);                       // 0x004593F0
    static Renderer *__cdecl CreateForTexture(Graphics::GraphicsDriver *device,
                                              const Multithreading::SynchSafePointer<Graphics::Texture> &target); // 0x0045AE70

    static ECBase::ECString s_physicsMaterialName;
    static ECBase::ECString s_physicsSemanticName;

    D3DDriver::D3DGraphicsDriverManager *driverManager;     // +0x4
    Graphics::GraphicsDriver *device;                       // +0x8
    Graphics::SwapChain *surface0C;                         // +0xC
    Graphics::RenderTarget *r10;                            // +0x10
    Multithreading::SynchSafePointer<Graphics::Texture> synch14;         // +0x14
    Graphics::RenderTarget *unk1C;                          // +0x1C
    Multithreading::SynchSafePointer<Graphics::Texture> synch20;         // +0x20
    Graphics::MaterialObjectInstance *physicsDebugMaterial; // +0x28
    ShaderParameterList vec2C;                              // +0x2C
    GraphicsStructures::Font *consoleFont;                  // +0x3C
    bool flag40;                                            // +0x40
    unsigned char flag41;                                   // +0x41
    unsigned char flag42;                                   // +0x42
    unsigned char flag43;                                   // +0x43
    unsigned char flag44;                                   // +0x44
    unsigned char flag45;                                   // +0x45
    unsigned char flag46;                                   // +0x46
    char pad_0047[0x1];                                     // +0x47
    int clearFlags;                                         // +0x48
    int unk4C;                                              // +0x4C
    ClearColor clearColor;                                  // +0x50
    FrameBufferEffects frameEffects;                        // +0x60
    FrameBufferEffects *savedFrameEffects;                  // +0x74
    MoviePlayerInternal *moviePlayer78;                     // +0x78
    unsigned char flag7C;                                   // +0x7C
    char pad_007D[0x3];                                     // +0x7D
};
typedef char Renderer_off_device[offsetof(Renderer, device) == 0x8 ? 1 : -1];
typedef char Renderer_off_synch14[offsetof(Renderer, synch14) == 0x14 ? 1 : -1];
typedef char Renderer_off_synch20[offsetof(Renderer, synch20) == 0x20 ? 1 : -1];
typedef char Renderer_off_vec2C[offsetof(Renderer, vec2C) == 0x2C ? 1 : -1];
typedef char Renderer_off_flag40[offsetof(Renderer, flag40) == 0x40 ? 1 : -1];
typedef char Renderer_off_clearFlags[offsetof(Renderer, clearFlags) == 0x48 ? 1 : -1];
typedef char Renderer_off_clearColor[offsetof(Renderer, clearColor) == 0x50 ? 1 : -1];
typedef char Renderer_off_frameEffects[offsetof(Renderer, frameEffects) == 0x60 ? 1 : -1];
typedef char Renderer_off_savedFrameEffects[offsetof(Renderer, savedFrameEffects) == 0x74 ? 1 : -1];
typedef char Renderer_off_flag7C[offsetof(Renderer, flag7C) == 0x7C ? 1 : -1];
typedef char Renderer_size[sizeof(Renderer) == 0x80 ? 1 : -1];

// The address library names the screenshot queue's default element (0x00C1EBB0) after this class.
template <class T> class VectorAtOrEmpty : public std::vector<T>
{
  public:
    static T s_default;
};
template <class T> T VectorAtOrEmpty<T>::s_default;
} // namespace Renderer

// Free functions defined in Renderer.cpp, declared here once for all users.
namespace Graphics
{
class GraphicsDriver;
} // namespace Graphics
struct HWND__;
namespace Renderer
{
class Renderer;
} // namespace Renderer

namespace Renderer
{
void SetMultisampleRequest(int);
} // namespace Renderer

namespace Renderer
{
Renderer * CreateRenderer(::Graphics::GraphicsDriver *, ::HWND__ *, void *, int, int, int, int, int, int, int, bool);
} // namespace Renderer

namespace Renderer
{
Renderer * CreateOverlayRenderer(Renderer *);
} // namespace Renderer
