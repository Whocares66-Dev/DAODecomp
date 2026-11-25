#include "SmartData/Attribute.h"
// Candidate for 0x00A28240 Renderer::GTextureD3D9Impl::InitTextureFromFile. Check: python tools/daocheck.py <this file>

#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "Multithreading/SynchSafePointer.h"


namespace Multithreading {
}

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    Multithreading::SynchSafePointer<int> Load(const ECBase::ECString& name, int flags, unsigned char allowAsync);
};
}

__declspec(noinline) void* __fastcall GetResourceTarget(const ResourceHandle* handle)
{
    return handle->target;
}



struct GTextureInner {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int GetFormat();
};

class GTexture {
public:
    virtual void vf00();
    virtual bool InitDynamicTexture(int width, int height, int format, int mipmaps, int targetWidth, int targetHeight);
    virtual bool InitTexture(void* image, int targetWidth, int targetHeight);
    virtual bool InitTextureFromFile(char* filename, int targetWidth, int targetHeight);
    virtual void Update(int level, int count, void* rects, void* image);
    virtual void vf14();
    virtual void vf18();
    virtual float* vf1C();
    virtual void vf20(int v);
    virtual void vf24();
    virtual void vf28();
    void CallOnChange(int v);
};

namespace Renderer {
class GTextureD3D9Impl : public GTexture {
public:
    char pad4[0x18];
    int field_0x1C;
    int field_0x20;
    int field_0x24;
    float field_0x28;
    float field_0x2C;
    float field_0x30;
    float field_0x34;
    ResourceHandle field_0x38;
    GTextureInner* field_0x40;
    void ReleaseTexture();
    virtual bool InitTextureFromFile(char* filename, int targetWidth, int targetHeight);
    virtual bool InitTextureFromResource(void* textureHandle, int width, int height);
};
}

// FUNCTION: 0x00A28240
bool Renderer::GTextureD3D9Impl::InitTextureFromFile(char* filename, int targetWidth, int targetHeight)
{
    if (field_0x1C == 0)
        return false;
    float* f = vf1C();
    if (f != 0) {
        field_0x28 = f[7];
        field_0x2C = f[8];
        field_0x30 = f[9];
        field_0x34 = f[10];
        vf20(0);
    }
    if (field_0x40 != 0) {
        ReleaseTexture();
        field_0x24 = 0;
        field_0x20 = 0;
    }
    if (filename == 0) {
        CallOnChange(0);
        return true;
    }
    {
        field_0x38 = *(ResourceHandle*)&TexManager::TextureManager::Get()->Load(ECBase::ECString(filename), 1, 0);
    }
    if (field_0x38.target != 0) {
        if (((SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)GetResourceTarget(&field_0x38))->Get() != 0) {
            GTextureInner* p = (GTextureInner*)((SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)GetResourceTarget(&field_0x38))->Get();
            field_0x40 = p;
            field_0x20 = targetWidth;
            field_0x24 = targetHeight;
            if (targetWidth == 0 || targetHeight == 0) {
                field_0x20 = p->v4();
                field_0x24 = field_0x40->v5();
            }
            CallOnChange(0);
            return true;
        }
    }
    field_0x24 = 0;
    field_0x20 = 0;
    return false;
}
