struct GMemory { static void __stdcall Free(void*); };
struct State { int a, b, c; ~State() throw(); };
void __fastcall FUN_00980BF0(State*);
inline State::~State() throw() { FUN_00980BF0(this); }
struct Holder { int x; ~Holder() throw(); void FUN_00924F90(); };
inline Holder::~Holder() throw() { FUN_00924F90(); }
struct Table;
void __fastcall FUN_00926390(Table**);
struct Hash { Table* table; void FUN_00924580(int); };
struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
struct GASObjectInterface { virtual ~GASObjectInterface() throw(); int pad[1]; };
struct GASObject : GRefCountBaseImpl, GASObjectInterface {
 Holder holder; State state; Hash* hash; int pad; 
 virtual ~GASObject() throw();
};
inline GASObject::~GASObject() throw() { Hash* p = hash; if (p) { FUN_00926390(&p->table); GMemory::Free(p); } }
struct GASEnvironment;
template<class T, class U> struct GASPrototype : T {
 State state1; State state2; Hash* hash2;
 virtual ~GASPrototype() throw();
};
// Releases the prototype's owned tables and state.
// FUNCTION: 0x009827C0
template<> GASPrototype<GASObject,GASEnvironment>::~GASPrototype() throw() {
 Hash* p = hash2; if (p) { p->FUN_00924580(0); if (p->table) GMemory::Free(p->table); GMemory::Free(p); }
}

