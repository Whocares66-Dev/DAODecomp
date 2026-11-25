#include "dao_vc8_intrin.h"
// The SDK and intrinsic headers give these functions incompatible prototypes.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "Renderer/Renderer.h"
#include "Renderer/MoviePlayerInternal.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialObjectInstance.h"

// the element vector's count constructor and _Tidy are out of line, as the exe calls them
template<> std::vector<Renderer::ShaderParameter>::vector(size_type);
template<> __declspec(nothrow) void std::vector<Renderer::ShaderParameter>::_Tidy();

// the clear colour (0, 0, 0, 1), set in member order: before frameEffects
static __forceinline void DefaultClearColor(Renderer::ClearColor* c)
{
    c->r = 0.0f; c->g = 0.0f; c->b = 0.0f; c->a = 1.0f;
}

// FUNCTION: 0x0045A7E0
Renderer::Renderer::Renderer(Graphics::GraphicsDriver* dev, int a2, int a3, int a4, unsigned char a5, unsigned char a6, unsigned char a7, unsigned char a8, bool a9)
    : device(dev), synch14((void*)0), synch20(0), field28(0), vec2C(0), flag45(a5), unk3C(0),
      flag41(1), flag44(1), flag46(a6), frameEffects((DefaultClearColor(&clearColor), 3)), savedFrameEffects(0), moviePlayer78(0), flag7C(1)
{
    unk4 = (int)D3DDriver::D3DGraphicsDriverManager::Get();
    if (unk4 != 0 && device != 0) {
        if (flag46 == 1) {
            surface0C = device->CreateSwapChain((HWND__*)a2, a3, a4, 1, 1, a9);
        } else {
            surface0C = device->CreateDefaultSwapChain(a9);
        }
        unk48 = 1;
        if (a7 != 0) {
            unk48 = 3;
            device->SetClearDepth(1.0f);
        }
        if (a8 != 0) {
            unk48 |= 4;
            device->SetClearStencil(0x7f);
        }
        synch14 = static_cast<void*>(0);
        r10 = 0;
        synch20 = static_cast<void*>(0);
        unk1C = 0;
        flag40 = 1;
        if (device != 0 && a5 == 1) {
            Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
            Graphics::MaterialObjectInstance* old = (Graphics::MaterialObjectInstance*)field28;
            if (old != 0) {
                delete old;
            }
            field28 = mgr->CreateInstance((void*)0xc1eb74);
            if (field28 != 0) {
                ((Graphics::MaterialObjectInstance*)field28)->SelectSemantic((void*)0xc1eb90);
            }
            moviePlayer78 = new MoviePlayerInternal(device);
        }
    }
}
