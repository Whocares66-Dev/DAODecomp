struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
struct GASObjectInterface { virtual ~GASObjectInterface() throw(); int pad; };
struct State { int unk0, unk4, unk8; };
struct Holder { int unk0; void FUN_00924F90(); };
void __fastcall FUN_00980BF0(State*);
void __fastcall FUN_00926390(void*);
namespace GMemory { void __stdcall Free(void*); }
struct GASObject : GRefCountBaseImpl, GASObjectInterface {
    Holder unk18; State unk1C; void* unk28; int unk2C;
    virtual ~GASObject() throw() {
        void* p = unk28;
        if (p) { FUN_00926390(p); GMemory::Free(p); }
        FUN_00980BF0(&unk1C); unk18.FUN_00924F90();
    }
};
struct GASExternalInterface : GASObject {};
struct GASEnvironment {};
struct GASBuffer { void* data; void FUN_00924580(int); };
template<class T, class E> struct GASPrototype : T {
    State unk30, unk3C; GASBuffer* unk48;
    virtual ~GASPrototype() throw();
};
// Releases the prototype's buffer and object state.
// FUNCTION: 0x009CBAD0 GASPrototype<GASExternalInterface,GASEnvironment>::~GASPrototype
template<class T, class E> GASPrototype<T,E>::~GASPrototype() throw() {
    GASBuffer* buf = unk48;
    if (buf) { buf->FUN_00924580(0); if (buf->data) GMemory::Free(buf->data); GMemory::Free(buf); }
    FUN_00980BF0(&unk3C); FUN_00980BF0(&unk30);
}
template GASPrototype<GASExternalInterface,GASEnvironment>::~GASPrototype();
