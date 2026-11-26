#include "Eclipse/IGraphicsInternal.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Stub.h"
#include <windows.h>
#include <string>
#include "Eclipse/IGraphics.h"  // verified class header (tools/adopt.py)

extern unsigned int g_streamingThreadId;

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId();
}

namespace Multithreading {
DWORD GetCurrentThreadId();
}

template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


namespace Renderer {
class ShaderParameter {
public:
    ShaderParameter(std::wstring n, int a7, int a8, int a9, int a10, int a11, int a12, int a13,
                    unsigned char a14, int a15);
    std::wstring name;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    unsigned char unk38;
    int unk3C;
};
}

namespace Renderer {
class Renderer {
public:
    void AddFrameBufferEffect(void* effect);
};
}

// From src/Rendering/0x005275C0_Eclipse_IGraphicsInternal_CreateModelNodeFromFile.cpp
// FUNCTION: 0x005275C0
void* Eclipse::IGraphicsInternal::CreateModelNodeFromFile(void* name, void* a2, void* a3, int a4, int a5, int a6)
{
    void* result;
    if (g_streamingThreadId != (unsigned int)-1 && Multithreading::GetCurrentThreadId() == g_streamingThreadId) {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObjectDirect(
            name, a2, (Graphics::IBaseObject*)a3, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), a4, a5, a6);
    } else {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObject(
            name, a2, (int)a3, a4, a5, a6);
    }
    if (result != 0)
        return result;
    if (g_streamingThreadId != (unsigned int)-1 && Multithreading::GetCurrentThreadId() == g_streamingThreadId) {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObjectDirect(
            (void*)&(*(const ECBase::ECString*)name + L".mmh"), a2, (Graphics::IBaseObject*)a3, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), a4, a5, a6);
    } else {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObject(
            (void*)&(*(const ECBase::ECString*)name + L".mmh"), a2, (int)a3, a4, a5, a6);
    }
    return result;
}

// From src/Rendering/0x005279D0_Renderer_ShaderParameter_ShaderParameter.cpp
// FUNCTION: 0x005279D0
Renderer::ShaderParameter::ShaderParameter(std::wstring n, int a7, int a8, int a9, int a10, int a11, int a12, int a13,
                                           unsigned char a14, int a15)
    : name(n)
{
    unk1C = a9;
    unk20 = a10;
    unk24 = a11;
    unk28 = a12;
    unk2C = a7;
    unk30 = a8;
    unk34 = a13;
    unk38 = a14;
    unk3C = a15;
}

// From src/Rendering/0x00527AC0_Eclipse_IGraphicsInternal_AddFrameBufferEffect.cpp
// FUNCTION: 0x00527AC0
void Eclipse::IGraphicsInternal::AddFrameBufferEffect(void* effect)
{
    // Slot 0x60 returns the renderer here; the shared interface leaves its return unspecified.
    typedef Renderer::Renderer* (__thiscall *GetRenderer)(IGraphics*);
    reinterpret_cast<GetRenderer>((*reinterpret_cast<void***>(this))[0x60 / sizeof(void*)])(this)->AddFrameBufferEffect(effect);
}
