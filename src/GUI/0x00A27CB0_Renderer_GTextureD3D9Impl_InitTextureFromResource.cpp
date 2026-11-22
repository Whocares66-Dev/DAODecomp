#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
struct Stub {
    int GetDword_0x0();
};

namespace SmartData {
struct Attribute {
    void* Get();
};
}

namespace GTexture {
struct GTexture {
    void CallOnChange(int force);
};
}

namespace Renderer {
class GTextureD3D9Impl {
public:
    virtual ~GTextureD3D9Impl();
    char pad4[0x1c];
    int field_0x20;
    int field_0x24;
    char pad2C[0x10];
    void* field_0x38;
    int pad3C;
    void* field_0x40;
    void ReleaseTexture();
    bool InitTextureFromResource(void* textureHandle, int width, int height);
};
}

// FUNCTION: 0x00A27CB0
bool Renderer::GTextureD3D9Impl::InitTextureFromResource(void* textureHandle, int width, int height)
{
    if (field_0x40 != 0) {
        ReleaseTexture();
        field_0x24 = 0;
        field_0x20 = 0;
    }
    if (*(int*)textureHandle != 0) {
        field_0x20 = width;
        field_0x24 = height;
        ((ResourceHandle*)&field_0x38)->operator=(*(const ResourceHandle*)textureHandle);
        int d = ((Stub*)textureHandle)->GetDword_0x0();
        field_0x40 = ((SmartData::Attribute*)d)->Get();
    }
    ((GTexture::GTexture*)this)->CallOnChange(0);
    return true;
}
