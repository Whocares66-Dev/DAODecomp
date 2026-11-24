#include "../../include/GFxFontResource.h"
#include "GRefCountImpl.h"
// FUNCTION: 0x0095E960
GFxFontResource::~GFxFontResource() throw()
{
    if (unk20) {
        for (unsigned i = 0; i < arr->size; i++)
            arr->data[i]->Notify(this);
    } else if (one) {
        one->Notify(this);
    }
    if (unk18.ops) ((Owner*)unk18.ops)->Release((void*)unk18.value);
    if (unk10) ((Ref*)unk10)->tbl->fn(unk10, 0);
    if (unkC.GetPtr()) ((Ref*)unkC.GetPtr())->tbl->fn(unkC.GetPtr(), 0);
}
// FUNCTION: 0x0095EA00
void GFxFontResource::vfunction2(void* output)
{
    void** __restrict out = (void**)output;
    void* resource = unk18.ops;
    if (resource) {
        typedef void (__thiscall *Retain)(void*, int);
        (*(Retain**)resource)[1](resource, unk18.value);
    }
    out[0] = unk18.ops;
    out[1] = (void*)unk18.value;
}
// FUNCTION: 0x00960270
GFxFontResource::GFxFontResource(Font* volatile input, int value) {
 Font* font = input; (Font* volatile&)unk10=0; unk14=value; unk18.ops=0; unk18.value=0;
 SetFonts(font);
 unk20 = 0; unk24 = 0; unk28 = 0; unk2A = 0;
}
// FUNCTION: 0x00960310
GFxFontResource* GFxFontResource::vfunction1(unsigned char flags)
{
    this->GFxFontResource::~GFxFontResource();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
// FUNCTION: 0x00960330
GFxFontResource::GFxFontResource(GFxFont* volatile input, ResourceHandle* handle) throw() {  GFxFont* font=input; unk10=0; unk14=0;
 unk18.ops=0; unk18.value=0;
 if (font) font->pRefCountImpl->pAddRef(font);
 if (unkC.GetPtr()) unkC.GetPtr()->pRefCountImpl->pRelease(unkC.GetPtr(),0);
 unkC.GetRawRef() =font;
 font = font ? font->GetTechnique() : 0; _ReadWriteBarrier(); GFxFont* other = font;
 if (other) other->pRefCountImpl->pAddRef(other);
 if (unk10) unk10->pRefCountImpl->pRelease(unk10,0);
 unk10=other;
 unk20=0; unk24=0;
 if (handle->ops) handle->ops->AddRef(handle->value);
 if (unk18.ops) unk18.ops->Release(unk18.value);
 unk18=*handle; _ReadWriteBarrier();
 unk28=0; unk2A=0;
}

