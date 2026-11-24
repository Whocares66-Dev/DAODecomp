#pragma once
#include "GRefCountBase.h"
#include "GRenderer.h"
#include <windows.h>
struct Handler;
class GTexture : public GRefCountBaseImpl {
public:
    class ChangeHandler {
    public:
        ChangeHandler() throw() {}
        virtual ~ChangeHandler() throw() {}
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
    __forceinline void Release() { if (InterlockedExchangeAdd((volatile LONG*)&RefCount, -1) - 1 == 0) delete this; }
};

// The change-handler interface occupies the secondary vptr at +0x10.
class GImageInfoBase : public GRefCountBase<GImageInfoBase>,
                       public GTexture::ChangeHandler {
public:
    virtual UInt GetWidth() const = 0;
    virtual UInt GetHeight() const = 0;
    virtual GTexture* FUN_0090D460(GRenderer*);
    virtual void vf10();
};

struct GTexturePtr { GTexture* p; inline ~GTexturePtr() throw() { if (p) p->Release(); } };

class GImageInfoBaseImpl : public GImageInfoBase {
public:
    GImageInfoBaseImpl(void*) throw();
    GImageInfoBaseImpl() { tex.p = 0; }
    virtual ~GImageInfoBaseImpl() throw();
    virtual void vf04(int, int);
    virtual GTexture* FUN_0090D460(GRenderer*);
    virtual void vf10();
    GTexturePtr tex; // +0x14
};

