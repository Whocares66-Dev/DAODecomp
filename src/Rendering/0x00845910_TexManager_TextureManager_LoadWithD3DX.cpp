#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <windows.h>
#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"

#include "Stub.h"



namespace TexManager {
class TextureManager {
public:
    static Multithreading::SynchSafePointer<Graphics::Texture> __stdcall LoadWithD3DX(void* data, unsigned int size, void* existing, int flag);
};
}

// FUNCTION: 0x00845910
Multithreading::SynchSafePointer<Graphics::Texture> __stdcall TexManager::TextureManager::LoadWithD3DX(void* data, unsigned int size, void* existing, int flag)
{
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver* dev = mgr->GetCurrentDriver();
    Multithreading::SynchSafePointer<Graphics::Texture> local(0);
    int one = 1;
    if (existing == 0) {
        int r = (int)dev->CreateTextureFromMemory(data, size);
        if (r != 0) {
            Graphics::Texture* tex = new Graphics::Texture();
            ((Stub*)tex)->SetDword_0xC(r);
            local = tex;
        } else {
            return Multithreading::SynchSafePointer<Graphics::Texture>(0);
        }
    } else {
        ((Multithreading::SynchSafePointer<Graphics::Texture>*)existing)->Get()->ReleaseNative();
        int r = (int)dev->CreateTextureFromMemory(data, size);
        ((Stub*)((Multithreading::SynchSafePointer<Graphics::Texture>*)existing)->Get())->SetDword_0xC(r);
        local = *(Multithreading::SynchSafePointer<Graphics::Texture>*)existing;
    }
    return local;
}
