#include <new>
#include "GRefCountBaseImpl.h"
struct GMemory { static void* __stdcall Alloc(unsigned);
    };
struct Ops { void (__thiscall *add)(void*);
    void (__fastcall *release)(void*,int);
    };
typedef GRefCountBaseImpl Ref;
__forceinline void release(Ref* p) { if(p) ((Ops**)p)[2]->release(p,0);
    }
class GFxState;
class GFxSharedState { public:
    virtual void* GetState();
    virtual ~GFxSharedState() throw() {} virtual void FUN_0090C2C0(unsigned,GFxState*);
    __forceinline void SetState(unsigned n, GFxState* p) { FUN_0090C2C0(n,p); }
    int pad;
    };
template<class T> class GFxLogBase { public:
    virtual ~GFxLogBase() throw() {} virtual bool vf04() { return true;
    } };
class GLock { public:
    GLock(unsigned) throw();
    char pad[24];
    };
class GFxSharedStateImpl : public GRefCountBaseImpl, public GFxSharedState, public GFxLogBase<GFxSharedStateImpl> { public:
    GFxSharedStateImpl(int*) throw();
    virtual void FUN_0090C2C0(unsigned,GFxState*);
    virtual void* GetState();
    virtual ~GFxSharedStateImpl() throw();
    char pad[28];
    };
class GFxState : public GRefCountBaseImpl { public:
    int type;
    __forceinline GFxState(int n) throw():type(n) { SetRefCountMode(1);
    } };
class GFxLog : public GFxState, public GFxLogBase<GFxLog> { public:
    __forceinline GFxLog() throw():GFxState(4) {} virtual ~GFxLog() throw();
    };
class GFxImageCreator : public GFxState { public:
    char flag;
    __forceinline GFxImageCreator() throw():GFxState(12),flag(0) {} };
class GFxFontCacheManager : public GFxState { public:
    GFxFontCacheManager(char) throw();
    char pad[60];
    };
class GFxTextClipboard : public GFxState { public:
    GFxTextClipboard() throw();
    char pad[20];
    };
class GFxTextKeyMap : public GFxState { public:
    GFxTextKeyMap() throw();
    char pad[12];
    GFxTextKeyMap* FUN_00926B20();
    };
struct Param { char pad[16];
    Ref* ref;
    };
template<class T> struct GPtr { T* p;
    __forceinline GPtr(T* x=0) : p(x) {} __forceinline operator T*()const {return p;} __forceinline GPtr& operator=(T* x) {p=x;return *this;} };
struct Link { Link* next;
    Link* prev;
    __forceinline Link() : next(this),prev(this) {} };
class GFxLoaderImpl : public GRefCountBaseImpl, public GFxSharedState, public GFxLogBase<GFxLoaderImpl> {
public:
    GPtr<GFxSharedStateImpl> shared;
    GPtr<Ref> other;
    Link link;
    GLock lock;
 GFxLoaderImpl(Param*) throw();
    virtual void* GetState();
    virtual ~GFxLoaderImpl() throw();
};
template<class T> __forceinline T* alloc() { T* p=(T*)GMemory::Alloc(sizeof(T));
    if(p) { p->unk4=0x56471e89;
    p->unk8=0x9fe1234a;
    } return p;
    }
// Initializes the loader and its default shared states.
// FUNCTION: 0x00915840
GFxLoaderImpl::GFxLoaderImpl(Param* p) throw(): shared(0),other(0),lock(0) {

 SetRefCountMode(1);
 if(p) { Ref* r=p->ref;
    if(r) ((Ops**)r)[2]->add(r);
    release(other);
    other=r;
    }
 GFxSharedStateImpl* s=alloc<GFxSharedStateImpl>();
   
    if(s) { s=new(s) GFxSharedStateImpl(0);
    } else s=0;
 release((Ref*)shared.p);
    shared=s;

    if(s) {
 GFxLog* l=alloc<GFxLog>();
   
    if(l) { l=new(l) GFxLog();
    } else l=0;
    shared.p->SetState(4,l);
    release((Ref*)l);
 GFxImageCreator* i=alloc<GFxImageCreator>();
   
    if(i) { i=new(i) GFxImageCreator();
    } else i=0;
    shared.p->SetState(12,i);
    release((Ref*)i);
 shared.p->SetState(16,0);
 GFxFontCacheManager* f=alloc<GFxFontCacheManager>();
   
    if(f) { f=new(f) GFxFontCacheManager(1);
    } else f=0;
    shared.p->SetState(17,f);
    release((Ref*)f);
 GFxTextClipboard* c=alloc<GFxTextClipboard>();
   
    if(c) { c=new(c) GFxTextClipboard();
    } else c=0;
    shared.p->SetState(23,c);
    release((Ref*)c);
 GFxTextKeyMap* k=alloc<GFxTextKeyMap>();
   
    if(k) { k=new(k) GFxTextKeyMap();
    } else k=0;
    k=k->FUN_00926B20();
    shared.p->SetState(24,k);
    release((Ref*)k);
 }
}
