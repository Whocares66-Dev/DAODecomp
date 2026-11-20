class GMemory { public: static void __stdcall Free(void*); };
class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int unk4; };
struct State { int unk0, unk4, unk8; };
struct Holder { int unk0; void FUN_00924F90(); };
struct Table;
void __fastcall FUN_00980BF0(State*);
void __fastcall FUN_00926390(Table**);
struct Storage { void* unk0; void FUN_00924580(int); };
class GASObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
 Holder unk18; State unk1C; Table** unk28; int unk2C;
 virtual ~GASObject() throw() {
  Table** p = unk28;
  if (p) { FUN_00926390(p); GMemory::Free(p); }
  FUN_00980BF0(&unk1C); unk18.FUN_00924F90();
 }
};
class GASStageObject : public GASObject {};
class GASEnvironment;
template<class T, class E> class GASPrototype : public T {
public:
 State unk30, unk3C; Storage* unk48;
 virtual ~GASPrototype() throw();
};
// Releases prototype state and its owned tables.
// FUNCTION: 0x009BDFE0 GASPrototype<GASStageObject,GASEnvironment>::~GASPrototype
 template<class T, class E> GASPrototype<T,E>::~GASPrototype() throw() {
 Storage* p = unk48;
 if (p) { p->FUN_00924580(0); if (p->unk0) GMemory::Free(p->unk0); GMemory::Free(p); }
 FUN_00980BF0(&unk3C); FUN_00980BF0(&unk30);
}
template class GASPrototype<GASStageObject,GASEnvironment>;
