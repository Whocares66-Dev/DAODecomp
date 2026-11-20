template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    int pad2[7];
    GASObject(int) throw();
    void vfunction16(void*, void*);
};
struct Ref;
struct RefTarget { void* unk0; void (__fastcall *unk4)(Ref*, int); };
struct Ref { int unk0, unk4; RefTarget* unk8; };
struct Source { void FUN_00939640(Ref**, int); };
struct Input { int pad0[30]; Source* unk78; };
class GASTextFieldObject : public GASObject {
public:
    volatile int unk30; int unk34; volatile int unk38;
    GASTextFieldObject(Input*) throw();
};
// Initializes a text field object from the input's associated state.
// FUNCTION: 0x00929890
GASTextFieldObject::GASTextFieldObject(Input* input) throw() : GASObject(0) {
    unk30 = 0; unk34 = 0; unk38 = 0;
    Source** source = &input->unk78;
    (*source)->FUN_00939640((Ref**)&input, 10);
    ((GASObject*)((char*)this + 16))->GASObject::vfunction16(source, input);
    Ref* ref = (Ref*)input;
    if (ref) ref->unk8->unk4(ref, 0);
}
