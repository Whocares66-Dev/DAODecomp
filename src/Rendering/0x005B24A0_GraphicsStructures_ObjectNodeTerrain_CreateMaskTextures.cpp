// Candidate for 0x005B24A0 GraphicsStructures::ObjectNodeTerrain::CreateMaskTextures.

#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
#define wstring HeaderWideString
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef wstring

// Keep the out-of-line game entry points on the verified standard string layout.
namespace std {
class wstring : public HeaderWideString {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring&);
};
}
namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    int a, b;
    __forceinline ~SynchSafePointer() { Release(); }
    void Release();
};
}

namespace Graphics {
class Texture;
class MaterialObjectInstance {
public:
    void SetTextureParameterFromHandle(void* name, ResourceHandle* texture_handle);
};
}

namespace TexManager {
class TextureManager {
public:
    Multithreading::SynchSafePointer<Graphics::Texture> CreateTexture(void* name, int width, int height, int mips, int format, int usage);
    static TextureManager* Get();
};
}

extern int g_terrainMaskTextureCounter;

namespace GraphicsStructures {
class ObjectNodeTerrain {
public:
    bool CreateMaskTextures(int width, int height, void* nameV, void* nameA, void* nameA2);
    char pad0[0x34];
    int unk34;
    int unk38;
    std::wstring s3c;
    std::wstring s58;
    std::wstring s74;
};
}

#pragma strict_gs_check(on)
#pragma inline_depth(0)
// FUNCTION: 0x005B24A0
bool GraphicsStructures::ObjectNodeTerrain::CreateMaskTextures(int width, int height, void* nameV, void* nameA, void* nameA2)
{
    if (*(Graphics::MaterialObjectInstance**)((char*)this - 0x30) != 0) {
        unk34 = width;
        unk38 = height;
        std::wstring text;
        ECBase::ECString::Format(&text, (unsigned short*)L"ObjectNodeTerrain Mask %d V", g_terrainMaskTextureCounter);
        Multithreading::SynchSafePointer<Graphics::Texture> hV = TexManager::TextureManager::Get()->CreateTexture(&text, width, height, 1, 0, 3);
        ECBase::ECString::Format(&text, (unsigned short*)L"ObjectNodeTerrain Mask %d A", g_terrainMaskTextureCounter++);
        Multithreading::SynchSafePointer<Graphics::Texture> hA = TexManager::TextureManager::Get()->CreateTexture(&text, width, height, 1, 0, 3);
        ECBase::ECString::Format(&text, (unsigned short*)L"ObjectNodeTerrain Mask %d A2", g_terrainMaskTextureCounter++);
        Multithreading::SynchSafePointer<Graphics::Texture> hA2 = TexManager::TextureManager::Get()->CreateTexture(&text, width, height, 1, 0, 3);
        (*(Graphics::MaterialObjectInstance**)((char*)this - 0x30))->SetTextureParameterFromHandle(nameV, (ResourceHandle*)&hV);
        (*(Graphics::MaterialObjectInstance**)((char*)this - 0x30))->SetTextureParameterFromHandle(nameA, (ResourceHandle*)&hA);
        (*(Graphics::MaterialObjectInstance**)((char*)this - 0x30))->SetTextureParameterFromHandle(nameA2, (ResourceHandle*)&hA2);
        s3c = *(const std::wstring*)nameV;
        s58 = *(const std::wstring*)nameA;
        s74 = *(const std::wstring*)nameA2;
        return true;
    }
    return false;
}

