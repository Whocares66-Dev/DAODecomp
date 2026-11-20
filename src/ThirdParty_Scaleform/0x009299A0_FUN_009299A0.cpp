struct GMemory { static void __stdcall Free(void*); };
struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
struct GASObjectInterface { virtual ~GASObjectInterface() throw(); int pad; };
struct Holder { int unk0; void FUN_00924F90(); };
struct State { int unk0, unk4, unk8; };
void __fastcall FUN_00980BF0(State*);
struct Object { void FUN_00926390(); };
struct GASObject : GRefCountBaseImpl, GASObjectInterface {
 Holder unk18; State unk1C; Object* unk28; int unk2C;
 virtual ~GASObject() throw();
};
inline GASObject::~GASObject() throw() {
 Object* p = unk28;
 if (p) { p->FUN_00926390(); GMemory::Free(p); }
 FUN_00980BF0(&unk1C);
 unk18.FUN_00924F90();
}
struct GASTextFieldObject : GASObject {
 int* unk30; int unk34; void* unk38;
 virtual ~GASTextFieldObject() throw();
};
// Frees text field state and destroys the object.
// FUNCTION: 0x009299A0
GASTextFieldObject::~GASTextFieldObject() throw() {
 GMemory::Free(unk38);
 int* p = unk30;
 if (p && --*p == 0) GMemory::Free(p);
}

