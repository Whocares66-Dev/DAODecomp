class GASObject;
struct RefThing { int pad[3]; int* FUN_00419080(); };
namespace GMemory { void __stdcall Free(void*); }
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int unk4; struct Ops { void (__thiscall *addRef)(GASObject*); void (__fastcall *release)(GASObject*, int); }* unk8; int unkC; };
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int unk4, unk8; };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(GASObject*) throw(); virtual ~GASObject() throw(); int pad1C[5]; void FUN_00920440(void*, GASObject*) throw(); };
template<class T> class GPtr { public: T* object; __forceinline ~GPtr() throw() { if (object) ((GRefCountBaseImpl*)object)->unk8->release(object, 0); } };
struct GASGlobalContext { void FUN_00939640(GASObject**, unsigned); };
struct GASEnvironment { char pad[0x78]; GASGlobalContext* global; };
class GASColorObject : public GASObject { public: int* volatile unk30; RefThing* volatile unk34; GASColorObject(GASEnvironment*, RefThing*) throw(); virtual ~GASColorObject() throw(); };
// Constructs a color object and initializes its prototype and reference.
// FUNCTION: 0x009BA680
GASColorObject::GASColorObject(GASEnvironment* env, RefThing* ref) throw() : GASObject(0), unk30(0), unk34(0) {
    unk34 = ref;
    if (ref) {
        int* p = ref->FUN_00419080();
        int* old = unk30; if (old && --*old == 0) GMemory::Free(old);
        unk30 = p;
    } else {
        int* old = unk30; if (old && --*old == 0) GMemory::Free(old);
        unk30 = 0;
    }
    env->global->FUN_00939640((GASObject**)&ref, 11);
    ((GASObject*)((char*)this + 0x10))->FUN_00920440(&env->global, (GASObject*)ref);
    if (ref) ((GRefCountBaseImpl*)ref)->unk8->release((GASObject*)ref, 0);
}


