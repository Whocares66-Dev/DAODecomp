#include "../../include/GFxImageResource.h"
#include "../../include/GImageInfoBaseImpl.h"

namespace EC {
class ChunkManager {
public:
    virtual void vf00();
    virtual unsigned int GetWidth();
};
}

class CCArea {
public:
    int pad0[0xc / 4];
    EC::ChunkManager* chunkManager;
    unsigned int GetWidth();
};

// From src/ThirdParty_Scaleform/0x00518760_GFxImageResource_GetWidth.cpp
// FUNCTION: 0x00518760
unsigned int GFxImageResource::GetWidth()
{
    EC::ChunkManager* cm = (EC::ChunkManager*)image.GetPtr();
    if (cm != 0)
        return cm->GetWidth();
    return 0;
}

// From src/ThirdParty_Scaleform/0x00518780_GFxImageResource_GetHeight.cpp
// FUNCTION: 0x00518780
unsigned int GFxImageResource::GetHeight()
{
    void* image = this->image.GetPtr();
    if (image)
        return ((unsigned int (__thiscall *)(void*))(*(void***)image)[2])(image);
    return 0;
}

// From src/ThirdParty_Scaleform/0x00913D70_FUN_00913D70.cpp
// FUNCTION: 0x00913D70
GFxImageResource::GFxImageResource(Image* source, int value) throw() : GFxResource(0), unk10(0), unk14(0) {
    if (source) source->vtable->AddRef(source);
    if (image.GetPtr()) ((Image*)image.GetPtr())->vtable->Release((Image*)image.GetPtr(), 0);
    image.GetRawRef() = (GImageInfoBase*)source;
    *(volatile int*)&unk18 = value;
}

// From src/ThirdParty_Scaleform/0x00913E00_FUN_00913E00.cpp
// FUNCTION: 0x00913E00
int GFxImageResource::vf08()
{
    return field18 | 0x100;
}

// From src/ThirdParty_Scaleform/0x0091DE90_FUN_0091DE90.cpp
// FUNCTION: 0x0091DE90
GFxImageResource::GFxImageResource(GImageInfoBase* source, const GFxResourceKey& sourceKey,
                                   unsigned use) throw() {
    key.iface = 0;
    key.handle = 0;

    if (source)
        source->pRefCountImpl->pAddRef(source);
    if (image.GetPtr())
        image.GetPtr()->pRefCountImpl->pRelease(image.GetPtr(), 0);
    image.GetRawRef() = source;

    if (sourceKey.iface)
        sourceKey.iface->AddRef(sourceKey.handle);
    if (key.iface)
        key.iface->Release(key.handle);
    key.iface = sourceKey.iface;
    key.handle = sourceKey.handle;
    unk18 = use;
}




