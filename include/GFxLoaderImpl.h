#pragma once
#include "GRefCountBase.h"
#include "GFxLogBase.h"

class GFxState;
class GFxSharedStateImpl;
struct Param;

class GFxFileConstants {};

class GFxSharedState : public GFxFileConstants {
public:
    virtual void* GetState() { return 0; }
    virtual ~GFxSharedState() throw() {}
    virtual void FUN_0090C2C0(unsigned, GFxState*);
    __forceinline void SetState(unsigned type, GFxState* state) { FUN_0090C2C0(type, state); }
    virtual GRefCountBaseImpl* FUN_0090C2E0(int);
    virtual void FUN_0090C300();
};

class GLock {
public:
    GLock(unsigned) throw();
    ~GLock();
    char pad[24];
};

class GFxLoaderImpl : public GRefCountBase<GFxLoaderImpl>, public GFxSharedState, public GFxLogBase<GFxLoaderImpl> {
public:
    template<class T> struct Ptr {
        T* p;
        __forceinline Ptr(T* value = 0) : p(value) {}
        __forceinline operator T*() const { return p; }
        __forceinline Ptr& operator=(T* value) { p = value; return *this; }
        ~Ptr() throw() {
            if (p) ((void (__fastcall *)(void*, int))((void***)p)[2][1])(p, 0);
        }
    };
    struct Link {
        Link* next;
        Link* prev;
        __forceinline Link() : next(this), prev(this) {}
    };
    Ptr<GFxSharedStateImpl> unk1C;
    Ptr<GRefCountBaseImpl> unk20;
    // The constructor initializes the links at +0x24/+0x28 and the lock at +0x2C.
    Link link;
    GLock lock;

    GFxLoaderImpl(Param*) throw();
    virtual void* GetState();
    virtual ~GFxLoaderImpl() throw();
};
