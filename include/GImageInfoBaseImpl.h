#pragma once
#include <windows.h>
#include "GRefCountBaseImpl.h"
class ImageSource;
class GTexture {
public:
    class ChangeHandler {
    public:
        virtual ~ChangeHandler() throw() {}
        virtual void NoOp_8(int, int) {}
        virtual bool vf08(ImageSource*);
    };
    virtual ~GTexture();
    virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual void vf1C(); virtual void vf20(); virtual void vf24(ChangeHandler*);
    virtual void vf28(ChangeHandler*);
    volatile LONG unk4;
    __forceinline void Release() { if (InterlockedExchangeAdd(&unk4, -1) - 1 == 0) delete this; }
};
struct GTexturePtr { GTexture* p; inline ~GTexturePtr() throw() { if (p) p->Release(); } };
struct ImageResource {
    virtual ~ImageResource();
    virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18();
    virtual void unk1C(); virtual void unk20(); virtual void unk24(void*);
    LONG refs;
};
struct ChangeHandler { virtual void unk00(); virtual void unk04(); virtual bool unk08(ImageSource*); };
struct ImageSource { virtual void unk00(); virtual void unk04(); virtual ImageResource* unk08(); };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GImageInfoBase : public GRefCountBase<GImageInfoBase>, public GTexture::ChangeHandler {
public:
    virtual void vf04() = 0;
    virtual void vf08() = 0; virtual ImageResource* FUN_0090D160(ImageSource*) = 0; virtual void vf10() = 0;
};
class GImageInfoBaseImpl : public GImageInfoBase {
public:
    GImageInfoBaseImpl(GTexture*) throw();
    virtual ~GImageInfoBaseImpl() throw();
    virtual ImageResource* FUN_0090D160(ImageSource* source);
    virtual void NoOp_8(int, int);
    virtual void vf10();
    GTexturePtr tex;
};




