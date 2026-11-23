#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
// The interface header describes the one-pointer string context under this name.
#define GASEnvironment GASStringContext
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
#undef GASEnvironment
struct GASStringContext { char* unk0; };
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
RefObj* __fastcall FUN_00980310(unsigned**, void*, const char*, int, unsigned);
struct StringTable { char pad[0x22c]; unsigned* table; };
struct StringRoot { char pad[0x10]; StringTable strings; };
__forceinline RefObj* FindEntry(StringTable* strings, const char* key, int len) { return ((RefObj* (__thiscall *)(unsigned**, const char*, int, unsigned))FUN_00980310)(&strings->table, key, len, 0); }

class GASObject : public GRefCountBaseImpl, public GASObjectInterface { public:
    virtual void vf3();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf15();
    int pad[5]; void vfunction13(GASStringContext*, RefObj**, GASValue*, unsigned char*); };
class GASTransformObject : public GASObject { public: virtual void vf4(); int pad[6]; };
template<class T, class E> class GASPrototype : public T { public: virtual bool vf13(GASStringContext*, char*, GASValue*); GASPrototype(GASStringContext*, GASObject*, int*) throw(); virtual ~GASPrototype() throw(); };
class GASTransformProto : public GASPrototype<GASTransformObject,GASEnvironment> { public: GASTransformProto(GASStringContext*, GASObject*, int*) throw(); virtual ~GASTransformProto() throw(); };
// Initializes transform prototype properties.
// FUNCTION: 0x009C47B0
GASTransformProto::GASTransformProto(GASStringContext* env, GASObject* prototype, int* value) throw() : GASPrototype<GASTransformObject,GASEnvironment>(env,prototype,value) {
 GASObject* receiver = reinterpret_cast<GASObject*>(static_cast<GASObjectInterface*>(this));
 GASValue v; v.type=0;
 unsigned char& flags = reinterpret_cast<unsigned char&>(value);
 RefObj*& entry = reinterpret_cast<RefObj*&>(prototype);
 flags=2; entry=FindEntry(&reinterpret_cast<StringRoot*>(env->unk0)->strings,"matrix",6); ++entry->refs; receiver->GASObject::vfunction13(env,&entry,&v,&flags); { RefObj* e = entry; --e->refs; if (e->refs == 0) e->FUN_009802B0(); }
 flags=6; entry=FindEntry(&reinterpret_cast<StringRoot*>(env->unk0)->strings,"concatenatedMatrix",18); ++entry->refs; receiver->GASObject::vfunction13(env,&entry,&v,&flags); { RefObj* e = entry; --e->refs; if (e->refs == 0) e->FUN_009802B0(); }
 flags=2; entry=FindEntry(&reinterpret_cast<StringRoot*>(env->unk0)->strings,"colorTransform",14); ++entry->refs; receiver->GASObject::vfunction13(env,&entry,&v,&flags); { RefObj* e = entry; --e->refs; if (e->refs == 0) e->FUN_009802B0(); }
 flags=6; entry=FindEntry(&reinterpret_cast<StringRoot*>(env->unk0)->strings,"concatenatedColorTransform",26); ++entry->refs; receiver->GASObject::vfunction13(env,&entry,&v,&flags); { RefObj* e = entry; --e->refs; if (e->refs == 0) e->FUN_009802B0(); }
 flags=2; entry=FindEntry(&reinterpret_cast<StringRoot*>(env->unk0)->strings,"pixelBounds",11); ++entry->refs; receiver->GASObject::vfunction13(env,&entry,&v,&flags); { RefObj* e = entry; --e->refs; if (e->refs == 0) e->FUN_009802B0(); }
 if(v.type>=5) v.FUN_00983360();
}



