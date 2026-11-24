#pragma once
#include "General/Token.h"
#include "Graphics/IMemoryFootprint.h"

#include "Graphics/TextureInternal.h"

namespace Graphics {
class TextureVolume : public Graphics::TextureInternal {
public:
    TextureVolume();
    virtual void Lock() = 0;
    virtual void Unlock() = 0;
    virtual ~TextureVolume();
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
};
}

