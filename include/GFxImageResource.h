#pragma once
class GRefCountBaseImpl;
struct GRefCountImpl {
    void (__thiscall* addRef)(GRefCountBaseImpl*);
    void (__fastcall* release)(GRefCountBaseImpl*, int);
};
class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int refCount;
    GRefCountImpl* refOps;
    void* unkC;
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GImageInfoBase : public GRefCountBase<GImageInfoBase> {};
template<class T> struct GPtr {
    T* pObject;
    __forceinline GPtr() { static_cast<T* volatile&>(pObject) = 0; }
};
struct GFxResourceKey {
    struct KeyInterface {
        virtual ~KeyInterface();
        virtual void AddRef(void*) = 0;
        virtual void Release(void*) = 0;
    };
    KeyInterface* iface;
    void* handle;
};
class GNewOverrideBase {};
class GFxResourceWeakLib;
class GFxResource : public GNewOverrideBase {
public:
    virtual ~GFxResource() throw();
    virtual GFxResourceKey GetPair();
    virtual unsigned int vfunction3();
    volatile int refCount;
    GFxResourceWeakLib* volatile weakLib;
    __forceinline GFxResource() { *(int*)&refCount = 1; weakLib = 0; }
    __forceinline GFxResource(int) : refCount(1), weakLib() {}
};
struct Image;
struct ImageVTable {
    void (__thiscall *AddRef)(Image*);
    void (__fastcall *Release)(Image*, int);
};
struct Image { int unk0, unk4; ImageVTable* vtable; };
class GFxImageResource : public GFxResource {
public:
    GPtr<GImageInfoBase> image;
    union { GFxResourceKey key; struct { int unk10, unk14; }; };
    union { volatile unsigned unk18; unsigned int field18; };
    virtual ~GFxImageResource() throw();
    GFxImageResource(Image*, int) throw();
    GFxImageResource(GImageInfoBase*, const GFxResourceKey&, unsigned) throw();
    unsigned int GetWidth();
    unsigned int GetHeight();
    virtual GFxResourceKey GetPair();
    virtual unsigned int vfunction3();
};




