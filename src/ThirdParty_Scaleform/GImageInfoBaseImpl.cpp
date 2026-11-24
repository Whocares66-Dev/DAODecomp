#include "../../include/GImageInfoBaseImpl.h"

struct ImageResource { virtual ~ImageResource(); virtual void unk04(); virtual void unk08(); virtual void unk0C(); virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C(); virtual void unk20(); virtual void unk24(void*); LONG refs; };
struct ImageSource { virtual void unk00(); virtual void unk04(); virtual ImageResource* unk08(); };
struct ChangeHandler { virtual void unk00(); virtual void unk04(); virtual bool unk08(ImageSource*); };

__forceinline void Release(ImageResource* p) { if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) delete p; }

template<class T>
__forceinline T* ReleaseObject(T* object) {
    if (object) {
        if (InterlockedExchangeAdd((volatile LONG*)&object->RefCount, -1) - 1)
            return 0;
    }
    return object;
}

// From src/ThirdParty_Scaleform/0x0090D0B0_FUN_0090D0B0.cpp
// FUNCTION: 0x0090D0B0
GImageInfoBaseImpl::GImageInfoBaseImpl(void* value) throw() {
    GTexture* texture = (GTexture*)value;
    if (texture) InterlockedExchangeAdd((volatile LONG*)&texture->RefCount, 1);
    tex.p = texture;
    if (texture) texture->vf24(this);
}

// From src/ThirdParty_Scaleform/0x0090D100_FUN_0090D100.cpp
// FUNCTION: 0x0090D100
GImageInfoBaseImpl::~GImageInfoBaseImpl() throw() {
    if (tex.p) tex.p->f10(this);
}

// From src/ThirdParty_Scaleform/0x0090D160_FUN_0090D160.cpp
// FUNCTION: 0x0090D160
GTexture* GImageInfoBaseImpl::FUN_0090D460(GRenderer* renderer) {
    ImageSource* source = (ImageSource*)renderer;
    ::ChangeHandler& handler = *(::ChangeHandler*)((char*)this + 0x10);
    ImageResource*& resource = *(ImageResource**)&tex.p;
    ImageResource* current = resource;
    if (current) return (GTexture*)current;
    {
        ImageResource* p = source->unk08();
        ImageResource* old = resource;
        if (resource) ::Release(resource);
        resource = p;
        if (p) {
            if (handler.unk08(source)) { resource->unk24(&handler); }
            else { old = resource; if (resource) ::Release(resource); resource = 0; }
        }
    }
    return (GTexture*)resource;
}

// From src/ThirdParty_Scaleform/0x0090D210_NoOp_8.cpp
// FUNCTION: 0x0090D210
void GImageInfoBaseImpl::vf04(int unused, int event)
{
    GTexture*& unk4 = tex.p;
    if (unk4 && event == 2) {
        unk4->f10((GTexture::ChangeHandler*)((char*)this ? (char*)this + 16 : NULL));
        GTexture* p = unk4;
        delete ReleaseObject(p);
        unk4 = 0;
    }
}

// FUNCTION: 0x0090D0A0 [thunk]:GImageInfoBaseImpl::`vector deleting destructor'
// FUNCTION: 0x009DCF60 GTexture::ChangeHandler::`scalar deleting destructor'
