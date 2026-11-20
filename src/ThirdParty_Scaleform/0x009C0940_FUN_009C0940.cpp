struct GMemory { static void __stdcall Free(void*); };
struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
struct GASObjectInterface { virtual ~GASObjectInterface() throw(); int pad; };
struct Holder { int unk0; void FUN_00924F90(); };
struct State { int unk0, unk4, unk8; };
void __fastcall FUN_00980BF0(State*);
struct Table { void* unk0; void FUN_00924580(int); };
struct Object { void FUN_00926390(); };
struct GASObject : GRefCountBaseImpl, GASObjectInterface {
 Holder unk18; State unk1C; Object* unk28; int unk2C;
 virtual ~GASObject() throw();
};
inline GASObject::~GASObject() throw() {
 Object* p = unk28;
 if (p) { p->FUN_00926390(); GMemory::Free(p); }
 FUN_00980BF0(&unk1C); unk18.FUN_00924F90();
}
struct GASMouse; struct GASEnvironment;
template<class T, class U> struct GASPrototype : GASObject {
 State unk30, unk3C; Table* unk48;
 virtual ~GASPrototype() throw();
};
// Releases prototype tables and state, then destroys its base object.
// FUNCTION: 0x009C0940
template<class T, class U> GASPrototype<T,U>::~GASPrototype() throw() {
 Table* p = unk48;
 if (p) { p->FUN_00924580(0); if (p->unk0) GMemory::Free(p->unk0); GMemory::Free(p); }
 FUN_00980BF0(&unk3C); FUN_00980BF0(&unk30);
}
template class GASPrototype<GASMouse,GASEnvironment>;
