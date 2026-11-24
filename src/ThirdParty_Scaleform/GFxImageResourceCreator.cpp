// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "../../include/GFxImageResourceCreator.h"

__forceinline GFxImageResourceCreator& GetImageCreator() { static GFxImageResourceCreator creator; return creator; }

// From src/ThirdParty_Scaleform/0x0091E4B0_FUN_0091E4B0.cpp
// FUNCTION: 0x0091E4B0
bool GFxImageResourceCreator::vf0C(void* imageData, void* resourceData, void* data0) {
    GFxResource** out = static_cast<GFxResource**>(imageData);
    GFxResource** unused = static_cast<GFxResource**>(resourceData);
    Data* data = (Data*)data0;
    Args args;
    args.out = out;
    args.e = data->p28;
    args.f = data->p14;
    args.a = 1; args.c = 0; args.b = 0; args.d = 0;
    args.g = data->p2c;
    args.h = data->p34;
    args.i = data->p44 || data->p20 != 0;
    Loader* loader = *(Loader**)((char*)data->p10 + 0x18);
    if (!loader) return false;
    Image* image = loader->Load(&args);
    if (!image) return false;
    GFxResource* resource = new GFxImageResource((GImageInfoBase*)image, GFxResource::Use_Bitmap);
    if (!resource) {
        ((void (__fastcall *)(Image*, int))image->vtable[1])(image, 0);
        return false;
    }
    {
        resource->AddRef();
        GFxResource** result = unused;
        if (*result) (*result)->Release();
        *result = resource;
        resource->Release();
        ((void (__fastcall *)(Image*, int))image->vtable[1])(image, 0);
        return true;
    }
}

// From src/ThirdParty_Scaleform/0x0091E5B0_FUN_0091E5B0.cpp
// FUNCTION: 0x0091E5B0
ResourceData* GFxImageResourceCreator::FUN_0091E5B0(ResourceData* out, void* data) {
    GFxImageResourceCreator& creator = GetImageCreator();
    if (data) {
        ((GFxResourceData::DataInterface&)creator).FUN_009CED30(data);
        out->data = data;
        out->iface = &creator;
    } else {
        out->iface = 0;
        out->data = 0;
    }
    return out;
}


