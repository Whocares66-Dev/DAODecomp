#pragma once
#include "General/Token.h"
#include "Graphics/IMemoryFootprint.h"

namespace Graphics {
class RenderStream : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual ~RenderStream();  // slot 0 of the table at +4, 0x008699A0
    virtual void GetMemoryFootprint(int* a, int* b);
};
}
