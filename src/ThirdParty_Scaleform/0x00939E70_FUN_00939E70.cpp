struct GMemory { static void __stdcall Free(void*); };
struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
struct GASObjectInterface { virtual ~GASObjectInterface() throw(); int pad; };
struct Holder { int unk0; void FUN_00924F90(); };
struct State { int unk0, unk4, unk8; };
void __fastcall FUN_00980BF0(State*);
struct Object { void FUN_00926390(); };
struct GASObject : GRefCountBaseImpl, GASObjectInterface {
 Holder unk18; State unk1C; Object* unk28; int unk2C; int* unk30;
 virtual ~GASObject() throw();
 void FUN_00939E70();
};
inline GASObject::~GASObject() throw() {
 Object* p = unk28;
 if (p) { p->FUN_00926390(); GMemory::Free(p); }
 FUN_00980BF0(&unk1C);
 unk18.FUN_00924F90();
}
// Releases a reference and destroys the object.
// FUNCTION: 0x00939E70
void GASObject::FUN_00939E70() {
 int* p = unk30;
 if (p && --*p == 0) GMemory::Free(p);
 GASObject::~GASObject();
}
