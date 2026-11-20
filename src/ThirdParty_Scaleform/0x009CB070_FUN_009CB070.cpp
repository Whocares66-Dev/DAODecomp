namespace GMemory { void __stdcall Free(void*); }
struct State { int pad[3]; };
void __fastcall FUN_00980BF0(State*);
void __fastcall FUN_00926390(void*);
struct Holder { void FUN_00924F90(); int unk0; };
struct Table { void* unk0; void FUN_00924580(int); };
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int unk4; };
class GASObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
 Holder unk18; State unk1C; void* unk28; int unk2C;
 virtual ~GASObject() throw() { void* p = unk28; if (p) { FUN_00926390(p); GMemory::Free(p); } FUN_00980BF0(&unk1C); unk18.FUN_00924F90(); }
};
class GASIme; class GASEnvironment;
template<class T, class E> class GASPrototype : public GASObject {
public:
 State unk30; State unk3C; Table* unk48;
 virtual ~GASPrototype() throw();
};
// Releases prototype tables and inherited object resources.
// FUNCTION: 0x009CB070
GASPrototype<GASIme, GASEnvironment>::~GASPrototype() throw() {
 Table* p = unk48;
 if (p) { p->FUN_00924580(0); if (p->unk0) GMemory::Free(p->unk0); GMemory::Free(p); }
 FUN_00980BF0(&unk3C); FUN_00980BF0(&unk30);
}
