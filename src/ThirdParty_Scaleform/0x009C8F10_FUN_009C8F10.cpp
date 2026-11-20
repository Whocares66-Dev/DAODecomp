struct GMemory { static void __stdcall Free(void*); };
struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
struct GASObjectInterface { virtual ~GASObjectInterface() throw(); int pad; };
struct Holder { int unk0; void FUN_00924F90(); };
struct State { int unk0, unk4, unk8; };
void __fastcall FUN_00980BF0(State*);
struct Table;
void __fastcall FUN_00926390(Table**);
struct GASObject : GRefCountBaseImpl, GASObjectInterface {
 Holder unk18; State unk1C; Table** unk28; int unk2C;
 virtual ~GASObject() throw();
};
inline GASObject::~GASObject() throw() {
 Table** p = unk28;
 if (p) { FUN_00926390(p); GMemory::Free(p); }
 FUN_00980BF0(&unk1C); unk18.FUN_00924F90();
}
struct GASColorTransformObject;
struct GASEnvironment;
struct Data { void* unk0; void FUN_00924580(int); };
template<class T, class E> struct GASPrototype : GASObject {
 int pad30[8]; State unk50; State unk5C; Data* unk68;
 virtual ~GASPrototype() throw();
};
// Destroys color transform state and the inherited object.
// FUNCTION: 0x009C8F10
template<> GASPrototype<GASColorTransformObject,GASEnvironment>::~GASPrototype() throw() {
 Data* p = unk68;
 if (p) { p->FUN_00924580(0); if (p->unk0) GMemory::Free(p->unk0); GMemory::Free(p); }
 FUN_00980BF0(&unk5C); FUN_00980BF0(&unk50);
}
