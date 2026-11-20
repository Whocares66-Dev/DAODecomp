#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
class GASObject;
struct RefTarget { void* unk0; void (__fastcall *unk4)(GASObject*, int); };
template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int unk4; RefTarget* unk8; int unkC; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int pad[7]; };
struct GASStringContext;
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface { public: GASObject(int) throw(); void FUN_00920440(GASStringContext*, GASObject*); };
template<class T> class GPtr { public: T* object; __forceinline ~GPtr() throw() { if (object) object->unk8->unk4(object, 0); } };
struct GASGlobalContext { GPtr<GASObject> FUN_00939640(unsigned); };
struct GASStringContext { GASGlobalContext* global; };
struct Input { int pad0[30]; GASStringContext context; };
void FUN_009A4920(GASStringContext*, GASObject*);
void FUN_009A42A0(Input*, GASObject*, GASObject*);
struct Zero { int value; __forceinline Zero(int n) : value(n) {} };
class GASStyleSheetObject : public GASObject { public: virtual ~GASStyleSheetObject() throw(); Zero unk30; GASStyleSheetObject(Input*) throw(); };
// Initializes the stylesheet object and its associated state.
// FUNCTION: 0x009AE150
GASStyleSheetObject::GASStyleSheetObject(Input* input) throw() : GASObject(0), unk30(0) {
    GASObject* object = (GASObject*)((char*)this + 16);
    { GPtr<GASObject> ptr = input->context.global->FUN_00939640(0x21);
    _ReadWriteBarrier();
    object->GASObject::FUN_00920440(&input->context, ptr.object); }
    FUN_009A4920(&input->context, object);
    FUN_009A42A0(input, object, object);
}


