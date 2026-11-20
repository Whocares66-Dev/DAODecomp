struct GMemory { static void __stdcall Free(void*); };
struct GRefCountBaseImpl { int unk4,unk8,unkC; virtual ~GRefCountBaseImpl() throw(); };
struct GASObjectInterface { int unk4; virtual ~GASObjectInterface(); };
struct Holder { void* unk0; void FUN_00924F90(); };
struct State { int unk0,unk4,unk8; };
void __fastcall FUN_00980BF0(State*);
struct RefObj { int unk0,unk4,unk8,refCount; void FUN_009802B0(); };
struct Obj { void FUN_00926390(); };
struct GASObject : GRefCountBaseImpl, GASObjectInterface {
 Holder holder; State state; Obj* obj; int unk2C; RefObj* ref;
 virtual ~GASObject() throw() {
   Obj* p = obj;
   if (p) { p->FUN_00926390(); GMemory::Free(p); }
   FUN_00980BF0(&state);
   holder.FUN_00924F90();
 }
 void FUN_009B5660();
};
// Releases the reference at +0x30 before destroying the GASObject subobject.
// FUNCTION: 0x009B5660
void GASObject::FUN_009B5660() {
 RefObj* r = ref;
 if (--r->refCount == 0) r->FUN_009802B0();
 this->GASObject::~GASObject();
}
