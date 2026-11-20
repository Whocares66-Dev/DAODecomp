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
struct GASSelection : GASObject {};
struct GASEnvironment {};
struct Entry { void* data; void FUN_00924580(int); };
template<class T, class E> struct GASPrototype : T {
 State unk30, unk3C; Entry* unk48;
 virtual ~GASPrototype() throw();
};
// Releases prototype state and destroys the object.
// FUNCTION: 0x009BF280
template<> GASPrototype<GASSelection,GASEnvironment>::~GASPrototype() throw() {
 Entry* p = unk48;
 if (p) { p->FUN_00924580(0); if (p->data) GMemory::Free(p->data); GMemory::Free(p); }
 FUN_00980BF0(&unk3C); FUN_00980BF0(&unk30);
}
