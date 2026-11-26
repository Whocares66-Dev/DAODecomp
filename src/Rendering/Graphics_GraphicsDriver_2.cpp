#include "Graphics/GraphicsDriver.h"

class GraphicsObjectStandIn {
public:
    virtual ~GraphicsObjectStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10(int arg);
};

class TextureStandIn {
public:
    virtual ~TextureStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(int stage);
};

class GraphicsObject {
public:
    virtual ~GraphicsObject();
    virtual void slot1();
    virtual void slot2(int value);
};

class ShaderParamStandIn {
public:
    virtual ~ShaderParamStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7(int index, float *values);
};

class BufferStandIn {
public:
    virtual ~BufferStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    unsigned char unk18;
};

namespace GraphicsStructures {
class FontGlyphBatch {
public:
    ~FontGlyphBatch();
};
}

// From src/Rendering/0x0053A830_Graphics_GraphicsDriver_vfunction69.cpp
// FUNCTION: 0x0053A830
void Graphics::GraphicsDriver::vfunction69(void *object, int arg)
{
    ((GraphicsObjectStandIn *)object)->slot10(arg);
}

// From src/Rendering/0x0053A850_Graphics_GraphicsDriver_SetTexture.cpp
// FUNCTION: 0x0053A850
void Graphics::GraphicsDriver::SetTexture(void *texture, int stage)
{
    ((TextureStandIn *)texture)->slot3(stage);
}

// From src/Rendering/0x0053A870_Graphics_GraphicsDriver_vfunction70.cpp
// FUNCTION: 0x0053A870
void Graphics::GraphicsDriver::vfunction70(void *object, int value)
{
    ((GraphicsObject *)object)->slot2(value);
}

// From src/Rendering/0x0053A8B0_Graphics_GraphicsDriver_SetShaderParameterFloat4.cpp
// FUNCTION: 0x0053A8B0
void Graphics::GraphicsDriver::SetShaderParameterFloat4(void *param, int index, float *values)
{
    ((ShaderParamStandIn *)param)->slot7(index, values);
}

// From src/Rendering/0x0053AA50_Graphics_GraphicsDriver_UnlockBuffer.cpp
// FUNCTION: 0x0053AA50
void Graphics::GraphicsDriver::UnlockBuffer(void *buffer)
{
    BufferStandIn *b = (BufferStandIn *)buffer;
    if ((b->unk14 & 2) != 0 && b->unk18 == 0) {
        b->unk14 = 0;
        b->unk10 = 0;
        b->unk0C = 0;
        return;
    }
    b->slot3();
}

// From src/Rendering/0x0053AC50_Graphics_GraphicsDriver_DestroyFontGlyphBatch.cpp
// FUNCTION: 0x0053AC50
void Graphics::GraphicsDriver::DestroyFontGlyphBatch(void *batch)
{
    if (batch != 0) {
        ((GraphicsStructures::FontGlyphBatch *)batch)->~FontGlyphBatch();
        ::operator delete(batch);
    }
}
