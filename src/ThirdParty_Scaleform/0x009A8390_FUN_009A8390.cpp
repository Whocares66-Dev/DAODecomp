struct GMemory { static void __stdcall Free(void*); };
struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
struct GASObjectInterface { virtual ~GASObjectInterface() throw(); int unk4; };
struct State { int pad[3]; };
void __fastcall FUN_00980BF0(State*);
struct Holder { void* p; void FUN_00924F90(); };
struct Table;
void __fastcall FUN_00926390(Table**);
struct GASObject : GRefCountBaseImpl, GASObjectInterface {
 Holder unk18; State unk1C; Table** unk28; int unk2C;
 virtual ~GASObject() throw() { Table** p=unk28; if(p) { FUN_00926390(p); GMemory::Free(p); } FUN_00980BF0(&unk1C); unk18.FUN_00924F90(); }
};
struct GASEnvironment; struct GASRectangleObject;
struct TableContainer { void* unk0; void FUN_00924580(int); };
template<class T, class E> struct GASPrototype : GASObject {
 State unk30, unk3C; TableContainer* unk48;
 virtual ~GASPrototype() throw();
};
// Releases the prototype's table and object state.
// FUNCTION: 0x009A8390
template<> GASPrototype<GASRectangleObject,GASEnvironment>::~GASPrototype() throw() {
 TableContainer* p=unk48; if(p) { p->FUN_00924580(0); if(p->unk0) GMemory::Free(p->unk0); GMemory::Free(p); }
 FUN_00980BF0(&unk3C); FUN_00980BF0(&unk30);
}
