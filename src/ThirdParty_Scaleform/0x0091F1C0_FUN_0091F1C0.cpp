#include "GRefCountBaseImpl.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GFxMovieDefBindStates : public GRefCountBaseImpl {
public:
    GRefCountBaseImpl* unk10[8];
    static __forceinline void* operator new(unsigned n) throw() {
        void* p = GMemory::Alloc(n);
        if (p) {
            ((int*)p)[1] = 0x56471e89;
            ((unsigned*)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    GFxMovieDefBindStates(void*) throw();
    GFxMovieDefBindStates(const GFxMovieDefBindStates&) throw();
};
int** __fastcall FUN_0090F280(int**);
struct RefOps { void (__thiscall *add)(GRefCountBaseImpl*); void (__fastcall *release)(GRefCountBaseImpl*, int); };
class GFxSharedState { public: virtual void vf00(); virtual ~GFxSharedState(); virtual void vf08(); virtual GRefCountBaseImpl* vfunction3(int); int unk4,unk8; };
class GFxLoaderImpl : public GRefCountBaseImpl, public GFxSharedState { public: int unk1C; GRefCountBaseImpl* unk20; };
class GFxLoadStates : public GRefCountBaseImpl { public:
 GFxMovieDefBindStates* unk10;
 GRefCountBaseImpl *unk14,*unk18,*unk1C,*unk20,*unk24,*unk28,*unk2C,*unk30,*unk34,*unk38;
 GFxLoaderImpl* unk3C;
 int* unk40; char unk44; int unk48,unk4C,unk50;
 GFxLoadStates(GFxLoaderImpl*, GFxSharedState*, GFxMovieDefBindStates*) throw();
};
#define RELEASE(p) if(p) ((RefOps*)(p)->GRefCountBaseImpl::unk8)->release((p),0)
#define ADD(p) if(p) ((RefOps*)(p)->GRefCountBaseImpl::unk8)->add(p)
#define GET(field,id) { GRefCountBaseImpl* p=bag->vfunction3(id); ADD(p); RELEASE(field); field=p; RELEASE(p); }
// Initializes the load state references from the loader and state bag.
// FUNCTION: 0x0091F1C0
GFxLoadStates::GFxLoadStates(GFxLoaderImpl* loader, GFxSharedState* bag, GFxMovieDefBindStates* bind) throw() {
 *(GRefCountBaseImpl* volatile*)&unk10 = 0;
 *(GRefCountBaseImpl* volatile*)&unk14 = 0;
 *(GRefCountBaseImpl* volatile*)&unk18 = 0;
 *(GRefCountBaseImpl* volatile*)&unk1C = 0;
 *(GRefCountBaseImpl* volatile*)&unk20 = 0;
 *(GRefCountBaseImpl* volatile*)&unk24 = 0;
 *(GRefCountBaseImpl* volatile*)&unk28 = 0;
 *(GRefCountBaseImpl* volatile*)&unk2C = 0;
 *(GRefCountBaseImpl* volatile*)&unk30 = 0;
 *(GRefCountBaseImpl* volatile*)&unk34 = 0;
 *(GRefCountBaseImpl* volatile*)&unk38 = 0;
 *(GRefCountBaseImpl* volatile*)&unk3C = 0;
 FUN_0090F280(&unk40);
 unk44=0;
 _ReadWriteBarrier();
 unk48=0;
 unk4C=0;
 unk50=0;
 SetRefCountMode(1);
 ADD(loader); RELEASE(unk3C); unk3C=loader;
 GRefCountBaseImpl* p=loader->unk20; ADD(p); RELEASE(unk38); unk38=p;
 if(!bag) bag=loader;
 GFxMovieDefBindStates* b;
 if(bind)
     b=new GFxMovieDefBindStates(*bind);
 else
     b=new GFxMovieDefBindStates((void*)bag);
 RELEASE(unk10); unk10=b;
 GET(unk14,4);
 GET(unk18,13);
 GET(unk1C,14);
 GET(unk24,17);
 GET(unk20,22);
 GET(unk28,1);
 GET(unk2C,28);
 GET(unk30,29);
 GET(unk34,31);
}

