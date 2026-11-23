#include "../../include/GImageInfo.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Handler;

struct HandlerMethods { void* unk0; void (__fastcall *release)(Handler*, int); };

struct Handler { int pad[2]; HandlerMethods* methods; };

template<class T>
__forceinline T* ReleaseObject(T* object) {
    if (object) {
        if (InterlockedExchangeAdd(&object->refCount, -1) - 1)
            return 0;
    }
    return object;
}

template<class T> __forceinline T* ReleaseTexture(T* object) { if (object) { if (InterlockedExchangeAdd(&object->refCount, -1) - 1) return 0; } return object; }

// From src/ThirdParty_Scaleform/0x0090D020_FUN_0090D020.cpp
// FUNCTION: 0x0090D020
int GImageInfo::vfunction2() {
    int value = width;
    if (value == 0) {
        int* data = &*(int*)&image;
        if (*data != 0)
            return *(int*)((char*)*data + 0x14);
        value = 0;
    }
    return value;
}

// From src/ThirdParty_Scaleform/0x0090D040_FUN_0090D040.cpp
// FUNCTION: 0x0090D040
int GImageInfo::vfunction3() {
    if (value != 0)
        return value;
    GImageInfo* data = (GImageInfo*)this->data;
    if (data != 0)
        return *(int*)((char*)data + 0x18);
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090D060_FUN_0090D060.cpp
// FUNCTION: 0x0090D060
bool GImageInfo::vf08(GRenderer* unused)
{
    void ***p = (void***)texture;
    if (p && image) {
        typedef bool (__thiscall *Callback)(void *, void *, int, int);
        if (((Callback)(*p)[2])(p, (char*)image + 16, width, height))
            return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x0090D270_FUN_0090D270.cpp
// FUNCTION: 0x0090D270
GImageInfo::GImageInfo(GImage* image, bool flag) throw() {
    if (image) ((GImage::RefCountOps*)image->unk8)->addRef(image);
    unk18 = image;
    unk24 = flag;
    unk1C = 0;
    unk20 = 0;
}

// From src/ThirdParty_Scaleform/0x0090D2E0_FUN_0090D2E0.cpp
// FUNCTION: 0x0090D2E0
GImageInfo::GImageInfo(void* p, int a, int b, bool c) throw()

{
    if (p) (*(void (__thiscall ***)(void*))((char*)p + 8))[0](p);
    unk18 = (GImage*)p; unk1C = a; unk20 = b; unk24 = c;
}

// From src/ThirdParty_Scaleform/0x0090D340_GImageInfo_GImageInfo.cpp
// FUNCTION: 0x0090D340
GImageInfo::GImageInfo(void* texture, int width, int height) : GImageInfoBaseImpl(texture) { raw18=0; raw24=0; this->width=width; this->height=height; }

// From src/ThirdParty_Scaleform/0x0090D380_FUN_0090D380.cpp
// FUNCTION: 0x0090D380
GImageInfo::~GImageInfo() throw() { _ReadWriteBarrier(); if (handler) handler->methods->release(handler, 0); }

// From src/ThirdParty_Scaleform/0x0090D440_GImageInfo_SetTexture.cpp
// FUNCTION: 0x0090D440
void GImageInfo::SetTexture(void* texture, int width, int height)
{
    this->width = width;
    this->height = height;
    FUN_0090D3B0(texture);
}

// From src/ThirdParty_Scaleform/0x0090D460_FUN_0090D460.cpp
// FUNCTION: 0x0090D460
GTexture* GImageInfo::FUN_0090D460(GRenderer* renderer) {
    GTexture* result = texture;
    if (result) return result;
    {
        if (!image) return result;
        GTexture* resource = renderer->CreateTexture();
        GTexture* old = texture;
        delete ReleaseObject(old);
        texture = resource;
        if (resource) {
            GTexture::ChangeHandler* handler = this;
            if (handler->vf08(renderer)) texture->vf24(handler);
            else {
                GTexture* old = texture;
                delete ReleaseObject(old);
                texture = 0;
            }
        }
        if (texture && unk24) {
            if (image) ((GImage::RefCountOps*)image->unk8)->release(image, 0);
            image = 0;
        }
    }
    return texture;
}

// From src/ThirdParty_Scaleform/0x0090D540_FUN_0090D540.cpp
// FUNCTION: 0x0090D540
void GImageInfo::vf04(int a, int b) {
    GImageInfoBaseImpl::vf04(a, b);
    if (texture && b == 1 && !image) {
        GTexture::ChangeHandler* base = (GTexture::ChangeHandler*)((char*)this + 16);
        
        GTexture::ChangeHandler* handler = static_cast<GImageInfo*>(base) ? base : 0;
        texture->f10(handler);
        GTexture* old = texture;
        delete ReleaseTexture(old);
        texture = 0;
    }
}

// FUNCTION: 0x0090D2D0 [thunk]:GImageInfo::`vector deleting destructor'
