#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
struct Entry { char pad[12]; int refs; };
Entry* __fastcall FUN_00980310(unsigned**, void*, const char*, int, unsigned);
struct Value { unsigned char type; int data[3]; void FUN_00983360(); };
struct GASEnvironment { struct Data { char pad[0x22c]; unsigned* table; }; struct Root { char pad[0x10]; Data data; }; Root* data; };
__forceinline Entry* FindEntry(GASEnvironment::Data* data, const char* key, int len) { return ((Entry* (__thiscall *)(unsigned**, const char*, int, unsigned))FUN_00980310)(&data->table, key, len, 0); }
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); };

class GASObject : public GRefCountBaseImpl, public GASObjectInterface { public: int pad[6]; void vfunction13(GASEnvironment*, Entry**, Value*, unsigned char*); };
class GASTransformObject : public GASObject { public: int pad[6]; };
template<class T, class E> class GASPrototype : public T { public: GASPrototype(E*, GASObject*, int*) throw(); virtual ~GASPrototype() throw(); };
class GASTransformProto : public GASPrototype<GASTransformObject,GASEnvironment> { public: GASTransformProto(GASEnvironment*, GASObject*, int*) throw(); virtual ~GASTransformProto() throw(); };
// Initializes transform prototype properties.
// FUNCTION: 0x009C47B0
GASTransformProto::GASTransformProto(GASEnvironment* env, GASObject* prototype, int* value) throw() : GASPrototype<GASTransformObject,GASEnvironment>(env,prototype,value) {
 GASObject* receiver = reinterpret_cast<GASObject*>(static_cast<GASObjectInterface*>(this));
 Value v; v.type=0;
 unsigned char& flags = reinterpret_cast<unsigned char&>(value);
 Entry*& entry = reinterpret_cast<Entry*&>(prototype);
 flags=2; entry=FindEntry(&env->data->data,"matrix",6); ++entry->refs; receiver->GASObject::vfunction13(env,&entry,&v,&flags); { Entry* e = entry; --e->refs; if (e->refs == 0) reinterpret_cast<RefObj*>(e)->FUN_009802B0(); }
 flags=6; entry=FindEntry(&env->data->data,"concatenatedMatrix",18); ++entry->refs; receiver->GASObject::vfunction13(env,&entry,&v,&flags); { Entry* e = entry; --e->refs; if (e->refs == 0) reinterpret_cast<RefObj*>(e)->FUN_009802B0(); }
 flags=2; entry=FindEntry(&env->data->data,"colorTransform",14); ++entry->refs; receiver->GASObject::vfunction13(env,&entry,&v,&flags); { Entry* e = entry; --e->refs; if (e->refs == 0) reinterpret_cast<RefObj*>(e)->FUN_009802B0(); }
 flags=6; entry=FindEntry(&env->data->data,"concatenatedColorTransform",26); ++entry->refs; receiver->GASObject::vfunction13(env,&entry,&v,&flags); { Entry* e = entry; --e->refs; if (e->refs == 0) reinterpret_cast<RefObj*>(e)->FUN_009802B0(); }
 flags=2; entry=FindEntry(&env->data->data,"pixelBounds",11); ++entry->refs; receiver->GASObject::vfunction13(env,&entry,&v,&flags); { Entry* e = entry; --e->refs; if (e->refs == 0) reinterpret_cast<RefObj*>(e)->FUN_009802B0(); }
 if(v.type>=5) v.FUN_00983360();
}



