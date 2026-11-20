#include <windows.h>

class GNewOverrideBase {
public:
};

class GTexture : public GNewOverrideBase {
public:
    virtual ~GTexture();
    volatile LONG RefCount;
    void AddRef() { InterlockedExchangeAdd(&RefCount, 1); }
    void Release()
    {
        if ((InterlockedExchangeAdd(&RefCount, -1) - 1) == 0)
            delete this;
    }
    void CallOnChange(int event);
};

class GRendererNode {
public:
    GRendererNode* pPrev;
    GRendererNode* pNext;
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = 0;
        pNext = 0;
    }
};

class GTextureImplNode : public GTexture, public GRendererNode {
public:
    void* pRendererList;
    int pad14;
    int pad18;
};

namespace Renderer {
class GTextureD3D9Impl : public GTextureImplNode {
public:
    virtual ~GTextureD3D9Impl();
    int field_0x1C;
    int field_0x20;
    int field_0x24;
    float field_0x28;
    float field_0x2C;
    float field_0x30;
    float field_0x34;
    void* field_0x38;
    int pad3C;
    void* field_0x40;
    void ReleaseTexture();
    void RemoveFromRenderer();
};
}

// FUNCTION: 0x00A27C40
void Renderer::GTextureD3D9Impl::RemoveFromRenderer()
{
    if (field_0x40) {
        ReleaseTexture();
        field_0x24 = 0;
        field_0x20 = 0;
    }
    field_0x1C = 0;
    AddRef();
    CallOnChange(2);
    if (pNext)
        RemoveNode();
    Release();
}
