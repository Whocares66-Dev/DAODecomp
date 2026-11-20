struct Ref;
struct RefTarget { void* unk0; void (__fastcall *unk4)(Ref*, int); };
struct Ref { int unk0, unk4; RefTarget* unk8; };
struct Source;
struct Input { int pad0[30]; Source* unk78; };
struct Source { void FUN_00939640(Ref**, int); };
struct Receiver {
    virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfC();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C(Source**, Ref*);
};
void FUN_009A4920(int, int);
struct Object { int pad0[4]; Receiver unk10; void FUN_009BAD80(Input*); };
// Calls a receiver using a value obtained from the input, then releases it.
// FUNCTION: 0x009BAD80
void Object::FUN_009BAD80(Input* input) {
    Ref* ref;
    input->unk78->FUN_00939640(&ref, 0x1d);
    unk10.vf3C(&input->unk78, ref);
    if (ref) ref->unk8->unk4(ref, 0);
    FUN_009A4920((int)&input->unk78, (int)&unk10);
}

