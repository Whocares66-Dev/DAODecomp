template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int pad[7]; };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    GASObject(int) throw();
    void vfunction16(void*, void*);
};
struct Ref;
struct RefTarget { void* unk0; void (__fastcall *unk4)(Ref*, int); };
struct Ref { int unk0, unk4; RefTarget* unk8; };
struct Source { void FUN_00939640(Ref**, int); };
struct Input { int pad0[30]; Source* unk78; };
int** __fastcall FUN_0090F280(int**);
struct SoundState { int* unk30; __forceinline SoundState() { FUN_0090F280(&unk30); } };
class GASSoundObject : public GASObject {
public:
    SoundState state; int unk34;
    GASSoundObject(Input*) throw();
};
// Initializes a sound object from its input's associated state.
// FUNCTION: 0x009B9A00
GASSoundObject::GASSoundObject(Input* input) throw() : GASObject(0) {
    unk34 = 0;
    Source** source = &input->unk78;
    (*source)->FUN_00939640((Ref**)&input, 8);
    ((GASObject*)((char*)this + 16))->GASObject::vfunction16(source, input);
    Ref* ref = (Ref*)input;
    if (ref) ref->unk8->unk4(ref, 0);
}

