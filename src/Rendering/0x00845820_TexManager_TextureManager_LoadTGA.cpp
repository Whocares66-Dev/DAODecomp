#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <windows.h>
#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"

#include "Stub.h"

typedef Multithreading::SynchSafePointer<Graphics::Texture> SSP;

namespace TexManager {
void* __cdecl CreateTextureFromTGA(const void* tgaHeader, void* device);

class TextureManager {
public:
    static void* __stdcall LoadTGA(void* out, void* data, void* existing, int size);
};
}

// FUNCTION: 0x00845820
void* __stdcall TexManager::TextureManager::LoadTGA(void* out, void* data, void* existing, int size)
{
    volatile int tmp = 0;
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    void* dev = mgr->GetCurrentDriver();
    if (existing == 0) {
        Graphics::Texture* tex = new Graphics::Texture();
        void* r = CreateTextureFromTGA(data, dev);
        ((Stub*)tex)->SetDword_0xC(r);
        ((SSP*)out)->SSP::SynchSafePointer(tex);
    } else {
        ((SSP*)existing)->Get()->ReleaseNative();
        void* r = CreateTextureFromTGA(data, dev);
        ((Stub*)((SSP*)existing)->Get())->SetDword_0xC(r);
        ((SSP*)out)->SSP::SynchSafePointer(*(SSP*)existing);
    }
    return out;
}
