// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxImageResourceCreator.h"

struct GFxImageResourceCreatorData
{
    char pad0[0x10];
    void *p10;
    int p14;
    char pad18[8];
    int p20;
    char pad24[4];
    int p28, p2c;
    char pad30[4];
    int p34;
    char pad38[12];
    char p44;
};

struct Args
{
    int a, b, c;
    GFxResource **out;
    int d, e, f, g, h;
    bool i;
};

struct Image
{
    char pad[8];
    void (**vtable)();
};

struct GFxImageResourceCreatorLoader
{
    virtual void f0();
    virtual Image *Load(Args *);
};

__forceinline GFxImageResourceCreator &GetImageCreator()
{
    static GFxImageResourceCreator creator;
    return creator;
}

// From src/ThirdParty_Scaleform/0x0091E4B0_FUN_0091E4B0.cpp
// FUNCTION: 0x0091E4B0
bool GFxImageResourceCreator::CreateResource(DataHandle imageData, GFxResourceBindData *resourceData,
                                             GFxLoadStates *data0) const
{
    GFxResource **out = static_cast<GFxResource **>(imageData);
    GFxResource **unused = reinterpret_cast<GFxResource **>(resourceData);
    GFxImageResourceCreatorData *data = (GFxImageResourceCreatorData *)data0;
    Args args;
    args.out = out;
    args.e = data->p28;
    args.f = data->p14;
    args.a = 1;
    args.c = 0;
    args.b = 0;
    args.d = 0;
    args.g = data->p2c;
    args.h = data->p34;
    args.i = data->p44 || data->p20 != 0;
    GFxImageResourceCreatorLoader *loader = *(GFxImageResourceCreatorLoader **)((char *)data->p10 + 0x18);
    if (!loader)
        return false;
    Image *image = loader->Load(&args);
    if (!image)
        return false;
    GFxResource *resource = new GFxImageResource((GImageInfoBase *)image, GFxResource::Use_Bitmap);
    if (!resource)
    {
        ((void(__fastcall *)(Image *, int))image->vtable[1])(image, 0);
        return false;
    }
    {
        resource->AddRef();
        GFxResource **result = unused;
        if (*result)
            (*result)->Release();
        *result = resource;
        resource->Release();
        ((void(__fastcall *)(Image *, int))image->vtable[1])(image, 0);
        return true;
    }
}

// From src/ThirdParty_Scaleform/0x0091E5B0_FUN_0091E5B0.cpp
// FUNCTION: 0x0091E5B0
GFxResourceData GFxImageResourceCreator::CreateImageResourceData(GImage *pimage)
{
    static GFxImageResourceCreator creator;
    if (pimage)
        return GFxResourceData(&creator, pimage);
    return GFxResourceData();
}

// Emitted from the inline virtuals in gfx/GFxResourceHandle.h through the
// creator's vftable.
// FUNCTION: 0x009CED30 GFxResourceData::DataInterface::AddRef
// FUNCTION: 0x0095EB50 GFxResourceData::DataInterface::Release
