#pragma once
#include "Graphics/TextureInternal.h"
#include "General/Token.h"
#include "Graphics/IMemoryFootprint.h"


namespace Graphics {
class TextureCubeMap : public Graphics::TextureInternal {
public:
    virtual ~TextureCubeMap();  // slot 0, 0x00554D10
    TextureCubeMap();
    virtual void LockFace() = 0;
    virtual void UnlockFace() = 0;
    virtual void vf1C() = 0;
    virtual void vf24() = 0;
};
}

