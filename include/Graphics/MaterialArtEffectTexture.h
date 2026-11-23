#pragma once
#include "Graphics/MaterialArtTexture.h"

#include <string>

namespace Graphics {
class MaterialArtEffectTexture : public Graphics::MaterialArtTexture {
public:
    virtual ~MaterialArtEffectTexture();  // slot 0, 0x00508D30
    virtual void GetMemoryFootprint(int *bytes, int *extra);  // override slot 1, matched, 0x00508CF0
    MaterialArtEffectTexture();
    virtual int GetType();
    void SetEffectSource(const void* effectName, const void* resourceName);
    std::wstring effectName;  // +0x34 own, 1 files; also: ? effectName (own, 2 files)
    std::wstring resourceName;  // +0x50 own, 3 files
};
}


