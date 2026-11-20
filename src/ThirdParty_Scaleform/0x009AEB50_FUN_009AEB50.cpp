class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int unk4, unk8, unkC, unk10, unk14; };
class GASObject : public GRefCountBaseImpl, public GASObjectInterface { public: virtual ~GASObject() throw(); void* unk28; };
void __fastcall FUN_00926390(void*);
void __fastcall FUN_00924F90(void*);
struct State;
void __fastcall FUN_00980BF0(State*);
void __fastcall FUN_009AEAE0(void*);
namespace GMemory { void __stdcall Free(void*); }
inline GASObject::~GASObject() throw() {
    void* ptr = unk28;
    if (ptr) { FUN_00926390(ptr); GMemory::Free(ptr); }
    FUN_00980BF0((State*)((char*)this + 0x1c));
    FUN_00924F90((char*)this + 0x18);
}
// Destroys state at offset 0x30, then the GASObject base.
// FUNCTION: 0x009AEB50
void __fastcall FUN_009AEB50(GASObject* object) {
    FUN_009AEAE0((char*)object + 0x30);
    object->GASObject::~GASObject();
}
