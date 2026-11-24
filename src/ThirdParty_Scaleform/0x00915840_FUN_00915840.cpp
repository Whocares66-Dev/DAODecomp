// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxImageCreator.h"
#include "GFxLogBase.h"
#include "GFxLoaderImpl.h"
#include <new>
#include "GRefCountBaseImpl.h"
struct Ops { void (__thiscall *add)(void*);
    void (__fastcall *release)(void*,int);
    };
typedef GRefCountBaseImpl Ref;
__forceinline void release(Ref* p) { if(p) ((Ops**)p)[2]->release(p,0);
    }
class GFxSharedStateImpl : public GRefCountBaseImpl, public GFxSharedState, public GFxLogBase<GFxSharedStateImpl> { public:
    GFxSharedStateImpl(int*) throw();
    virtual GFxSharedState* GetSharedImpl() const;
    virtual ~GFxSharedStateImpl() throw();
    char pad[28];
    };

class GFxLog : public GFxState, public GFxLogBase<GFxLog> { public:
    __forceinline GFxLog() throw():GFxState(GFxState::State_Log) {} virtual ~GFxLog() throw();
    };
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
inline void GFxSharedState::SetLog(GFxLog* plog) { SetState(4, plog); }
inline void GFxSharedState::SetImageCreator(GFxImageCreator* pcreator) { SetState(12, pcreator); }
inline void GFxSharedState::SetFontPackParams(GFxFontPackParams* pparams) { SetState(16, (GFxState*)pparams); }
inline void GFxSharedState::SetFontCacheManager(GFxFontCacheManager* pmanager) { SetState(17, pmanager); }
inline void GFxSharedState::SetTextClipboard(GFxTextClipboard* pclipboard) { SetState(23, pclipboard); }
inline void GFxSharedState::SetTextKeyMap(GFxTextKeyMap* pkeymap) { SetState(24, pkeymap); }

struct Param { char pad[16];
    Ref* ref;
    };
template<class T> __forceinline T* alloc() { T* p=(T*)GMemory::Alloc(sizeof(T));
    if(p) { GRefCountBaseImpl::InitNewRefCountMem(p);
    } return p;
    }
// Initializes the loader and its default shared states.
// FUNCTION: 0x00915840
GFxLoaderImpl::GFxLoaderImpl(Param* p) throw(): unk1C(0),unk20(0),lock(0) {

 SetRefCountMode(1);
 if(p) { Ref* r=p->ref;
    if(r) ((Ops**)r)[2]->add(r);
    release(unk20);
    unk20=r;
    }
 GFxSharedStateImpl* s=alloc<GFxSharedStateImpl>();
   
    if(s) { s=::new(s) GFxSharedStateImpl(0);
    } else s=0;
 release((Ref*)unk1C.p);
    unk1C=s;

    if(s) {
 GFxLog* l=alloc<GFxLog>();
   
    if(l) { l=::new(l) GFxLog();
    } else l=0;
    unk1C.p->SetLog(l);
    release((Ref*)l);
 GFxImageCreator* i=alloc<GFxImageCreator>();
   
    if(i) { i=::new(i) GFxImageCreator();
    } else i=0;
    unk1C.p->SetImageCreator(i);
    release((Ref*)i);
 unk1C.p->SetFontPackParams(0);
 GFxFontCacheManager* f=alloc<GFxFontCacheManager>();
   
    if(f) { f=::new(f) GFxFontCacheManager(1);
    } else f=0;
    unk1C.p->SetFontCacheManager(f);
    release((Ref*)f);
 GFxTextClipboard* c=alloc<GFxTextClipboard>();
   
    if(c) { c=::new(c) GFxTextClipboard();
    } else c=0;
    unk1C.p->SetTextClipboard(c);
    release((Ref*)c);
 GFxTextKeyMap* k=alloc<GFxTextKeyMap>();
   
    if(k) { k=::new(k) GFxTextKeyMap();
    } else k=0;
    k=k->FUN_00926B20();
    unk1C.p->SetTextKeyMap(k);
    release((Ref*)k);
 }
}
