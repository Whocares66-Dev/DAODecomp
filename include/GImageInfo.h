#pragma once
#include <windows.h>

class GRenderer;
struct Handler;

class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl() throw();
    union { LONG unk4; volatile LONG refCount; };
    int unk8;
    int unkC;
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GImage : public GRefCountBase<GImage> {
public:
    struct RefCountOps {
        void (__thiscall *addRef)(GImage*) throw();
        void (__fastcall *release)(GImage*, int);
    };
};

class GTexture : public GRefCountBaseImpl {
public:
    class ChangeHandler {
    public:
        ChangeHandler() throw() {}
        virtual ~ChangeHandler() throw();
        virtual void vf04(int, int);
        virtual bool vf08(GRenderer*);
    };

    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24(ChangeHandler*);
    virtual void f10(ChangeHandler*);
};

class GRenderer : public GRefCountBase<GRenderer> {
public:
    virtual void GetRenderCaps();
    virtual GTexture* CreateTexture();
};

// The change-handler interface occupies the secondary vptr at +0x10.
class GImageInfoBase : public GRefCountBase<GImageInfoBase>,
                       public GTexture::ChangeHandler {
public:
    virtual ~GImageInfoBase() throw();
    virtual int vfunction2() = 0;
    virtual int vfunction3() = 0;
    virtual GTexture* FUN_0090D460(GRenderer*);
    virtual void vf10();
};

class GImageInfoBaseImpl : public GImageInfoBase {
public:
    GImageInfoBaseImpl(void*);
    GImageInfoBaseImpl() : texture(0) {}
    virtual ~GImageInfoBaseImpl() throw();
    virtual void vf04(int, int);
    GTexture* texture; // +0x14
};

class GImageInfo : public GImageInfoBaseImpl {
public:
    GImageInfo(GImage*, bool) throw();
    GImageInfo(void*, int, int, bool) throw();
    GImageInfo(void*, int, int);
    virtual ~GImageInfo() throw();

    // Primary vftable, after the deleting destructor.
    virtual int vfunction2();
    virtual int vfunction3();
    virtual GTexture* FUN_0090D460(GRenderer*);
    virtual void vf10();

    // Overrides of the secondary change-handler interface.
    virtual void vf04(int, int);
    virtual bool vf08(GRenderer*);

    void FUN_0090D3B0(void*);
    void SetTexture(void*, int, int);

    // Aliases preserve the access types used by the matched implementations.
    union { GImage* image; GImage* unk18; int* data; Handler* handler; volatile int raw18; }; // +0x18
    union { int width; int unk1C; }; // +0x1C
    union { int height; int unk20; int value; }; // +0x20
    union { bool unk24; volatile char raw24; }; // +0x24
};
